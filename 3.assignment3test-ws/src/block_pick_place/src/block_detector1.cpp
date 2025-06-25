#include <ros/ros.h>
#include <sensor_msgs/Image.h>
#include <sensor_msgs/CameraInfo.h>
#include <geometry_msgs/PoseStamped.h>
#include <cv_bridge/cv_bridge.h>
#include <opencv2/opencv.hpp>
#include <image_geometry/pinhole_camera_model.h>
#include <message_filters/subscriber.h>
#include <message_filters/synchronizer.h>
#include <message_filters/sync_policies/approximate_time.h>

ros::Publisher block_pose_pub;
image_geometry::PinholeCameraModel cam_model;
bool cam_info_received = false;

void camInfoCb(const sensor_msgs::CameraInfoConstPtr& cam_info_msg) {
    if (!cam_info_received) {
        cam_model.fromCameraInfo(cam_info_msg);
        cam_info_received = true;
        ROS_INFO("Camera info received and model initialized.");
    }
}

void imageCb(const sensor_msgs::ImageConstPtr& rgb_msg, const sensor_msgs::ImageConstPtr& depth_msg) {
    if (!cam_info_received) return;

    // Convert RGB and Depth images
    cv_bridge::CvImagePtr cv_ptr = cv_bridge::toCvCopy(rgb_msg, "bgr8");
    cv::Mat rgb = cv_ptr->image;
    cv_bridge::CvImagePtr depth_ptr = cv_bridge::toCvCopy(depth_msg, sensor_msgs::image_encodings::TYPE_16UC1);
    cv::Mat depth = depth_ptr->image;

    

    // Convert to HSV
    cv::Mat hsv;
    cv::cvtColor(rgb, hsv, cv::COLOR_BGR2HSV);

    /*
    Below code is for detectimg red colored blocks:
    */
    //Threshold for red (two ranges in HSV)
    cv::Mat lower_red_mask, upper_red_mask, mask;
    cv::inRange(hsv, cv::Scalar(0, 70, 50), cv::Scalar(10, 255, 255), lower_red_mask);
    cv::inRange(hsv, cv::Scalar(170, 70, 50), cv::Scalar(180, 255, 255), upper_red_mask);

    cv::bitwise_or(lower_red_mask, upper_red_mask, mask);

    /*
    !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
    */

    /*
    Below is the threshold for the green cylinder
    */
    // // Threshold for green
    // cv::Mat mask;
    // cv::inRange(hsv, cv::Scalar(35, 60, 60), cv::Scalar(85, 255, 255), mask);

    // // Morphological filtering
    // cv::erode(mask, mask, cv::Mat(), cv::Point(-1, -1), 2);
    // cv::dilate(mask, mask, cv::Mat(), cv::Point(-1, -1), 2);
    // // Optional smoothing
    // // cv::medianBlur(mask, mask, 5);

    /*
    !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
    */

    // Find contours
    std::vector<std::vector<cv::Point>> contours;
    cv::findContours(mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

    if (!contours.empty()) {
        size_t best_idx = -1;
        double max_area = 0;

        for (size_t i = 0; i < contours.size(); ++i) {
            double area = cv::contourArea(contours[i]);
            if (area > 1000.0 && area > max_area) {
                max_area = area;
                best_idx = i;
            }
        }

        if (best_idx != -1) {
            cv::Moments M = cv::moments(contours[best_idx]);
            if (M.m00 > 0) {
                int cx = int(M.m10 / M.m00);
                int cy = int(M.m01 / M.m00);

                // Ensure depth is valid
                uint16_t d = depth.at<uint16_t>(cy, cx);
                if (d == 0) {
                    ROS_WARN("Invalid depth at (%d, %d), skipping", cx, cy);
                    return;
                }

                float depth_m = d * 0.001f;  // mm to m

                // Project to 3D
                cv::Point2d uv(cx, cy);
                cv::Point3d xyz = cam_model.projectPixelTo3dRay(uv) * depth_m;

                ///Checkk xyz and i9ts orgin because x and y are interchanged

                // Publish block pose
                geometry_msgs::PoseStamped block_pose;
                block_pose.header = rgb_msg->header;
                block_pose.pose.position.x = xyz.x;
                block_pose.pose.position.y = xyz.y;
                block_pose.pose.position.z = xyz.z;
                block_pose.pose.orientation.w = 1.0;

                block_pose_pub.publish(block_pose);
                ROS_INFO("Block at: x=%.3f, y=%.3f, z=%.3f", xyz.x, xyz.y, xyz.z);

                // Optional debug drawing
                cv::circle(rgb, cv::Point(cx, cy), 5, cv::Scalar(0, 0, 255), -1);
            }
        }
    }

    // Show images for debug
    cv::imshow("RGB", rgb);
    cv::imshow("Mask", mask);
    cv::waitKey(1);
}

int main(int argc, char** argv) {
    ros::init(argc, argv, "block_detector");
    ros::NodeHandle nh;

    block_pose_pub = nh.advertise<geometry_msgs::PoseStamped>("block_pose", 1);
    ros::Subscriber cam_info_sub = nh.subscribe("/camera/color/camera_info", 1, camInfoCb);

    message_filters::Subscriber<sensor_msgs::Image> rgb_sub(nh, "/camera/color/image_raw", 1);
    message_filters::Subscriber<sensor_msgs::Image> depth_sub(nh, "/camera/aligned_depth_to_color/image_raw", 1);

    typedef message_filters::sync_policies::ApproximateTime<sensor_msgs::Image, sensor_msgs::Image> SyncPolicy;
    message_filters::Synchronizer<SyncPolicy> sync(SyncPolicy(10), rgb_sub, depth_sub);
    sync.registerCallback(boost::bind(&imageCb, _1, _2));

    ros::spin();
    return 0;
}