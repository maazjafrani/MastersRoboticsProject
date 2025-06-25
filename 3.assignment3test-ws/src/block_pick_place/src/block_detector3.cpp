#include <ros/ros.h>
#include <geometry_msgs/Point.h>
#include <sensor_msgs/Image.h>
#include <sensor_msgs/CameraInfo.h>
#include <cv_bridge/cv_bridge.h>
#include <opencv2/opencv.hpp>
#include <image_geometry/pinhole_camera_model.h>
#include <message_filters/subscriber.h>
#include <message_filters/synchronizer.h>
#include <message_filters/sync_policies/approximate_time.h>

ros::Publisher block_pub;
image_geometry::PinholeCameraModel cam_model;
bool cam_info_received = false;

void camInfoCb(const sensor_msgs::CameraInfoConstPtr& cam_info_msg) {
    if (!cam_info_received) {
        cam_model.fromCameraInfo(cam_info_msg);
        cam_info_received = true;
        ROS_INFO("Camera info received");
    }
}

void imageCb(const sensor_msgs::ImageConstPtr& color_msg, const sensor_msgs::ImageConstPtr& depth_msg) {
    if (!cam_info_received) return;

    cv_bridge::CvImagePtr color_ptr;
    cv_bridge::CvImagePtr depth_ptr;

    try {
        color_ptr = cv_bridge::toCvCopy(color_msg, "bgr8");
        depth_ptr = cv_bridge::toCvCopy(depth_msg, sensor_msgs::image_encodings::TYPE_16UC1);
    } catch (cv_bridge::Exception& e) {
        ROS_ERROR("cv_bridge exception: %s", e.what());
        return;
    }

    cv::Mat frame = color_ptr->image;
    cv::Mat depth = depth_ptr->image;

    // Convert to HSV color space
    cv::Mat hsv;
    cv::cvtColor(frame, hsv, cv::COLOR_BGR2HSV);

    // Threshold for red color (two ranges for hue wrap-around)
    cv::Mat lower_red_mask, upper_red_mask, red_mask;
    cv::inRange(hsv, cv::Scalar(0, 70, 50), cv::Scalar(10, 255, 255), lower_red_mask);
    cv::inRange(hsv, cv::Scalar(170, 70, 50), cv::Scalar(180, 255, 255), upper_red_mask);
    cv::bitwise_or(lower_red_mask, upper_red_mask, red_mask);

    // Morphological cleanup
    cv::morphologyEx(red_mask, red_mask, cv::MORPH_CLOSE, cv::getStructuringElement(cv::MORPH_ELLIPSE, cv::Size(7,7)));
    cv::morphologyEx(red_mask, red_mask, cv::MORPH_OPEN,  cv::getStructuringElement(cv::MORPH_ELLIPSE, cv::Size(5,5)));

    // Find contours
    std::vector<std::vector<cv::Point>> contours;
    cv::findContours(red_mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

    if (contours.empty()) {
        ROS_INFO_THROTTLE(1, "No red block detected");
        return;
    }

    // Find largest contour
    size_t largest_idx = 0;
    double largest_area = 0;
    for (size_t i = 0; i < contours.size(); i++) {
        double area = cv::contourArea(contours[i]);
        if (area > largest_area) {
            largest_area = area;
            largest_idx = i;
        }
    }
    if (largest_area < 500) {
        ROS_INFO_THROTTLE(1, "Largest contour too small");
        return;
    }

    // Centroid of largest contour
    cv::Moments M = cv::moments(contours[largest_idx]);
    int cx = int(M.m10 / M.m00);
    int cy = int(M.m01 / M.m00);

    // Get depth at centroid pixel
    uint16_t d = depth.at<uint16_t>(cy, cx);
    if (d == 0) {
        ROS_INFO_THROTTLE(1, "No depth at detected point");
        return;
    }

    float depth_m = d * 0.001f; // convert mm to meters
    cv::Point2d uv(cx, cy);
    cv::Point3d xyz = cam_model.projectPixelTo3dRay(uv) * depth_m;

    geometry_msgs::Point pt;
    pt.x = xyz.x;
    pt.y = xyz.y;
    pt.z = xyz.z;

    block_pub.publish(pt);
    ROS_INFO_THROTTLE(1, "Red block at: %.3f, %.3f, %.3f", pt.x, pt.y, pt.z);

    // Optional: visualize detection
    cv::circle(frame, cv::Point(cx, cy), 7, cv::Scalar(0,255,0), 3);
    cv::imshow("Red block detection", frame);
    cv::waitKey(1);
}

int main(int argc, char** argv) {
    ros::init(argc, argv, "block_detector");
    ros::NodeHandle nh;

    block_pub = nh.advertise<geometry_msgs::Point>("block_pose_sub", 10);

    ros::Subscriber cam_info_sub = nh.subscribe("/camera/color/camera_info", 1, camInfoCb);

    message_filters::Subscriber<sensor_msgs::Image> color_sub(nh, "/camera/color/image_raw", 1);
    message_filters::Subscriber<sensor_msgs::Image> depth_sub(nh, "/camera/aligned_depth_to_color/image_raw", 1);

    typedef message_filters::sync_policies::ApproximateTime<sensor_msgs::Image, sensor_msgs::Image> SyncPolicy;
    message_filters::Synchronizer<SyncPolicy> sync(SyncPolicy(10), color_sub, depth_sub);
    sync.registerCallback(boost::bind(&imageCb, _1, _2));

    ROS_INFO("Block detector node started.");
    ros::spin();

    cv::destroyAllWindows();
    return 0;
}
