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

    cv_bridge::CvImagePtr cv_ptr, depth_ptr;
    try {
        cv_ptr = cv_bridge::toCvCopy(rgb_msg, "bgr8");
        depth_ptr = cv_bridge::toCvCopy(depth_msg, sensor_msgs::image_encodings::TYPE_16UC1);
    } catch (cv_bridge::Exception& e) {
        ROS_ERROR("cv_bridge exception: %s", e.what());
        return;
    }

    cv::Mat rgb = cv_ptr->image;
    cv::Mat depth = depth_ptr->image;
    if (rgb.empty() || depth.empty()) {
        ROS_WARN("RGB or depth image is empty!");
        return;
    }

    // --- COLOR MASK (HSV) ---
    cv::Mat hsv;
    cv::cvtColor(rgb, hsv, cv::COLOR_BGR2HSV);

    // Adjust these HSV values for your block color and lighting!
    cv::Mat lower_mask, upper_mask, color_mask;
    cv::inRange(hsv, cv::Scalar(0, 100, 100), cv::Scalar(10, 255, 255), lower_mask);   // Lower red
    cv::inRange(hsv, cv::Scalar(160, 100, 100), cv::Scalar(180, 255, 255), upper_mask); // Upper red
    cv::bitwise_or(lower_mask, upper_mask, color_mask);

    // Morphological filtering to clean up mask
    cv::erode(color_mask, color_mask, cv::Mat(), cv::Point(-1,-1), 2);
    cv::dilate(color_mask, color_mask, cv::Mat(), cv::Point(-1,-1), 2);

    // --- EDGE DETECTION ---
    cv::Mat gray, edges;
    cv::cvtColor(rgb, gray, cv::COLOR_BGR2GRAY);
    cv::Canny(gray, edges, 100, 200);

    // --- COMBINE COLOR AND EDGE ---
    cv::Mat combined_mask;
    cv::bitwise_and(color_mask, edges, combined_mask);

    // If color mask is weak (e.g., in bad lighting), fallback to just edges
    int color_pixels = cv::countNonZero(color_mask);
    if (color_pixels < 100) { // Threshold: tune as needed
        combined_mask = edges.clone();
        ROS_WARN_THROTTLE(2.0, "Color mask weak, using edge-only detection.");
    }

    // --- FIND CONTOURS ---
    std::vector<std::vector<cv::Point>> contours;
    cv::findContours(combined_mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

    ROS_INFO_STREAM_THROTTLE(2.0, "Contours found: " << contours.size());

    if (!contours.empty()) {
        // Find largest contour (assume it's the block)
        size_t idx = 0;
        double max_area = 0;
        for (size_t i = 0; i < contours.size(); ++i) {
            double area = cv::contourArea(contours[i]);
            if (area > max_area) { max_area = area; idx = i; }
        }
        cv::Moments M = cv::moments(contours[idx]);
        if (M.m00 > 0) {
            int cx = int(M.m10 / M.m00);
            int cy = int(M.m01 / M.m00);

            // Search for valid depth in a small window
            float depth_m = 0.0f;
            int window = 3;
            for (int dx = -window; dx <= window; ++dx) {
                for (int dy = -window; dy <= window; ++dy) {
                    int nx = cx + dx, ny = cy + dy;
                    if (nx >= 0 && nx < depth.cols && ny >= 0 && ny < depth.rows) {
                        uint16_t d = depth.at<uint16_t>(ny, nx);
                        if (d > 0) {
                            depth_m = d * 0.001f;
                            goto found_valid_depth;
                        }
                    }
                }
            }
        found_valid_depth:
            if (depth_m == 0.0f) {
                ROS_WARN("No valid depth found near centroid.");
                return;
            }

            // Project pixel to 3D
            cv::Point2d uv(cx, cy);
            cv::Point3d xyz = cam_model.projectPixelTo3dRay(uv) * depth_m;

            geometry_msgs::PoseStamped block_pose;
            block_pose.header = rgb_msg->header;
            block_pose.pose.position.x = xyz.x;
            block_pose.pose.position.y = xyz.y;
            block_pose.pose.position.z = xyz.z;
            block_pose.pose.orientation.w = 1.0;

            block_pose_pub.publish(block_pose);
            ROS_INFO("Block at: %.3f, %.3f, %.3f", xyz.x, xyz.y, xyz.z);
        }
    } else {
        ROS_WARN_THROTTLE(2.0, "No block detected.");
    }

    // --- OPTIONAL: Show debug windows ---
    cv::imshow("Color Mask", color_mask);
    cv::imshow("Edges", edges);
    cv::imshow("Combined Mask", combined_mask);
    cv::waitKey(1);
}

int main(int argc, char** argv) {
    ros::init(argc, argv, "block_detector");
    ros::NodeHandle nh;

    block_pose_pub = nh.advertise<geometry_msgs::PoseStamped>("block_pose", 1);
    ros::Subscriber cam_info_sub = nh.subscribe("/camera/color/camera_info", 1, camInfoCb);

    message_filters::Subscriber<sensor_msgs::Image> rgb_sub(nh, "/camera/color/image_raw", 1);
    message_filters::Subscriber<sensor_msgs::Image> depth_sub(nh, "/camera/aligned_depth_to_color/image_raw", 1);

    typedef message_filters::sync_policies::ApproximateTime<sensor_msgs::Image, sensor_msgs::Image> MySyncPolicy;
    message_filters::Synchronizer<MySyncPolicy> sync(MySyncPolicy(10), rgb_sub, depth_sub);
    sync.registerCallback(boost::bind(&imageCb, _1, _2));

    ros::spin();
    return 0;
}
