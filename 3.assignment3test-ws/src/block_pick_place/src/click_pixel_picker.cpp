#include <ros/ros.h>
#include <sensor_msgs/Image.h>
#include <sensor_msgs/CameraInfo.h>
#include <cv_bridge/cv_bridge.h>
#include <opencv2/opencv.hpp>
#include <geometry_msgs/PoseStamped.h>
#include <image_geometry/pinhole_camera_model.h>

// Globals
cv::Mat current_rgb_image;
cv::Mat current_depth_image;
std_msgs::Header latest_rgb_header;
bool image_received = false;
bool depth_received = false;
bool cam_info_received = false;

image_geometry::PinholeCameraModel cam_model;
ros::Publisher surface_pose_pub;
ros::Publisher pick_pose_pub;
ros::Publisher place_pose_pub;

enum Mode { SURFACE, PICK, PLACE };
Mode current_mode = SURFACE;

void onMouse(int event, int x, int y, int, void*) {
    if (event != cv::EVENT_LBUTTONDOWN) return;

    if (!image_received || !depth_received || !cam_info_received) {
        ROS_WARN("Waiting for image, depth, and camera info...");
        return;
    }

    ROS_INFO("Clicked at pixel (u=%d, v=%d)", x, y);

    uint16_t depth_val = current_depth_image.at<uint16_t>(y, x);

    // Search nearby if depth is zero
    if (depth_val == 0) {
        ROS_WARN("Invalid depth at (%d, %d), searching nearby...", x, y);
        bool found = false;
        for (int dy = -2; dy <= 2 && !found; ++dy) {
            for (int dx = -2; dx <= 2 && !found; ++dx) {
                int nx = x + dx;
                int ny = y + dy;
                if (nx >= 0 && ny >= 0 && nx < current_depth_image.cols && ny < current_depth_image.rows) {
                    uint16_t neighbor_depth = current_depth_image.at<uint16_t>(ny, nx);
                    if (neighbor_depth > 0) {
                        depth_val = neighbor_depth;
                        x = nx;
                        y = ny;
                        found = true;
                    }
                }
            }
        }
        if (!found) {
            ROS_ERROR("No valid depth found near (%d, %d)", x, y);
            return;
        }
        ROS_INFO("Using valid nearby depth at (%d, %d)", x, y);
    }

    float depth_m = depth_val * 0.001f;  // Convert mm to meters
    cv::Point2d uv(x, y);
    cv::Point3d ray = cam_model.projectPixelTo3dRay(uv);  // Unit ray
    cv::Point3d xyz = ray * depth_m;

    ROS_INFO("3D Camera Coordinates: X=%.3f m, Y=%.3f m, Z=%.3f m", xyz.x, xyz.y, xyz.z);

    // Visual feedback
    cv::Scalar color;
    std::string mode_str;
    if (current_mode == SURFACE) {
        color = cv::Scalar(0, 255, 255); // Yellow
        mode_str = "MODE: SURFACE";
    } else if (current_mode == PICK) {
        color = cv::Scalar(0, 255, 0);   // Green
        mode_str = "MODE: PICK";
    } else {
        color = cv::Scalar(255, 0, 0);   // Blue
        mode_str = "MODE: PLACE";
    }
    cv::circle(current_rgb_image, cv::Point(x, y), 4, color, -1);
    cv::putText(current_rgb_image, mode_str, cv::Point(10,30), cv::FONT_HERSHEY_SIMPLEX, 1, cv::Scalar(0,0,255), 2);
    cv::imshow("RGB View", current_rgb_image);

    // Publish pose
    geometry_msgs::PoseStamped pose_msg;
    pose_msg.header = latest_rgb_header;
    pose_msg.pose.position.x = -xyz.y; 
    pose_msg.pose.position.y = xyz.x;
    pose_msg.pose.position.z = xyz.z;
    pose_msg.pose.orientation.w = 1.0;

    if (current_mode == SURFACE) {
        surface_pose_pub.publish(pose_msg);
        ROS_INFO("Published SURFACE PoseStamped to surface_pose topic.");
        current_mode = PICK;
    } else if (current_mode == PICK) {
        pick_pose_pub.publish(pose_msg);
        ROS_INFO("Published PICK PoseStamped to pick_pose topic.");
        current_mode = PLACE;
    } else { // PLACE
        place_pose_pub.publish(pose_msg);
        ROS_INFO("Published PLACE PoseStamped to place_pose topic.");
        current_mode = SURFACE;
    }
}

void rgbCallback(const sensor_msgs::ImageConstPtr& msg) {
    try {
        cv_bridge::CvImagePtr cv_ptr = cv_bridge::toCvCopy(msg, "bgr8");
        current_rgb_image = cv_ptr->image.clone();
        latest_rgb_header = msg->header;
        image_received = true;
        std::string mode_str;
        if (current_mode == SURFACE) mode_str = "MODE: SURFACE";
        else if (current_mode == PICK) mode_str = "MODE: PICK";
        else mode_str = "MODE: PLACE";
        cv::putText(current_rgb_image, mode_str, cv::Point(10,30), cv::FONT_HERSHEY_SIMPLEX, 1, cv::Scalar(0,0,255), 2);
        cv::imshow("RGB View", current_rgb_image);
        cv::waitKey(1);
    } catch (cv_bridge::Exception& e) {
        ROS_ERROR("RGB conversion error: %s", e.what());
    }
}

void depthCallback(const sensor_msgs::ImageConstPtr& msg) {
    try {
        cv_bridge::CvImagePtr depth_ptr = cv_bridge::toCvCopy(msg, sensor_msgs::image_encodings::TYPE_16UC1);
        current_depth_image = depth_ptr->image.clone();
        depth_received = true;
    } catch (cv_bridge::Exception& e) {
        ROS_ERROR("Depth conversion error: %s", e.what());
    }
}

void camInfoCallback(const sensor_msgs::CameraInfoConstPtr& cam_info_msg) {
    if (!cam_info_received) {
        cam_model.fromCameraInfo(cam_info_msg);
        cam_info_received = true;
        ROS_INFO("Camera intrinsics received.");
    }
}

int main(int argc, char** argv) {
    ros::init(argc, argv, "click_pixel_picker");
    ros::NodeHandle nh;

    // Initialize publishers
    surface_pose_pub = nh.advertise<geometry_msgs::PoseStamped>("surface_pose", 1);
    pick_pose_pub = nh.advertise<geometry_msgs::PoseStamped>("pick_pose", 1);
    place_pose_pub = nh.advertise<geometry_msgs::PoseStamped>("place_pose", 1);

    cv::namedWindow("RGB View", cv::WINDOW_NORMAL);
    cv::setMouseCallback("RGB View", onMouse, nullptr);

    ros::Subscriber rgb_sub = nh.subscribe("/camera/color/image_raw", 1, rgbCallback);
    ros::Subscriber depth_sub = nh.subscribe("/camera/aligned_depth_to_color/image_raw", 1, depthCallback);
    ros::Subscriber cam_info_sub = nh.subscribe("/camera/color/camera_info", 1, camInfoCallback);

    ROS_INFO("Click sequence: SURFACE -> PICK -> PLACE. Repeat as needed.");

    ros::Rate rate(30);
    while (ros::ok()) {
        ros::spinOnce();
        rate.sleep();
    }

    cv::destroyAllWindows();
    return 0;
}
