#include <ros/ros.h>
#include <sensor_msgs/Image.h>
#include <sensor_msgs/CameraInfo.h>
#include <cv_bridge/cv_bridge.h>
#include <opencv2/opencv.hpp>
#include <image_geometry/pinhole_camera_model.h>
#include <geometry_msgs/PoseStamped.h>


ros::Publisher pose_pub;
cv::Mat current_rgb_image;
cv::Mat current_depth_image;
bool image_received = false;
bool depth_received = false;
bool cam_info_received = false;
std_msgs::Header latest_rgb_header;


image_geometry::PinholeCameraModel cam_model;

// Mouse callback function
void onMouse(int event, int x, int y, int, void*) {
    if (event == cv::EVENT_LBUTTONDOWN) {
        ROS_INFO("Clicked at pixel (u=%d, v=%d)", x, y);

        // Always print normalized camera coordinates using intrinsics
        if (cam_info_received) {
            double fx = cam_model.fx();
            double fy = cam_model.fy();
            double cx = cam_model.cx();
            double cy = cam_model.cy();
            double X = (x - cx) / fx;
            double Y = (y - cy) / fy;
            ROS_INFO("Normalized camera coordinates: X=%.4f, Y=%.4f (Z=1)", X, Y);
        } else {
            ROS_WARN("Camera intrinsics not available yet.");
        }

        if (!current_rgb_image.empty() && current_rgb_image.type() == CV_8UC3) {
            cv::Vec3b color = current_rgb_image.at<cv::Vec3b>(y, x);
            ROS_INFO("RGB at (%d, %d): [R=%d, G=%d, B=%d]", x, y, color[2], color[1], color[0]);
        }

        if (!current_depth_image.empty() && cam_info_received) {
            uint16_t depth_val = current_depth_image.at<uint16_t>(y, x);

            // Fallback: search nearby pixels if depth is zero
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
                                x = nx;  // Update to valid depth pixel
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

            float depth_m = depth_val * 0.001f; // mm to meters
            cv::Point2d uv(x, y);
            cv::Point3d xyz = cam_model.projectPixelTo3dRay(uv) * depth_m;

            ROS_INFO("3D Camera Coordinates: X=%.3f m, Y=%.3f m, Z=%.3f m", xyz.x, xyz.y, xyz.z);

            // Optional: draw clicked point
            cv::circle(current_rgb_image, cv::Point(x, y), 4, cv::Scalar(0, 255, 0), -1);
            cv::imshow("RGB View", current_rgb_image);

            // === PUBLISH POSE ===
            geometry_msgs::PoseStamped pose_msg;
            pose_msg.header = latest_rgb_header;

            pose_msg.pose.position.x = std::abs(xyz.y); 
            pose_msg.pose.position.y = xyz.x;
            pose_msg.pose.position.z = xyz.z;
            pose_msg.pose.orientation.w = 1.0;

            pose_pub.publish(pose_msg);
            ROS_INFO("Published PoseStamped to topic.");

        } else {
            ROS_WARN("Depth or camera model not available.");
        }
    }
}

// RGB image callback
void rgbCallback(const sensor_msgs::ImageConstPtr& msg) {
    try {
        cv_bridge::CvImagePtr cv_ptr = cv_bridge::toCvCopy(msg, "bgr8");
        current_rgb_image = cv_ptr->image.clone();
        latest_rgb_header = msg->header;
        image_received = true;

        if (image_received) {
            cv::imshow("RGB View", current_rgb_image);
            cv::waitKey(1);
        }
    } catch (cv_bridge::Exception& e) {
        ROS_ERROR("RGB cv_bridge exception: %s", e.what());
    }
}

// Depth image callback
void depthCallback(const sensor_msgs::ImageConstPtr& msg) {
    try {
        cv_bridge::CvImagePtr depth_ptr = cv_bridge::toCvCopy(msg, sensor_msgs::image_encodings::TYPE_16UC1);
        current_depth_image = depth_ptr->image.clone();
        depth_received = true;
    } catch (cv_bridge::Exception& e) {
        ROS_ERROR("Depth cv_bridge exception: %s", e.what());
    }
}

// Camera info callback
void camInfoCallback(const sensor_msgs::CameraInfoConstPtr& cam_info_msg) {
    if (!cam_info_received) {
        cam_model.fromCameraInfo(cam_info_msg);
        cam_info_received = true;
        ROS_INFO("Camera info received.");
    }
}

int main(int argc, char** argv) {
    ros::init(argc, argv, "click_pixel_to_3d");
    ros::NodeHandle nh;


    pose_pub = nh.advertise<geometry_msgs::PoseStamped>("block_pose", 1);
    cv::namedWindow("RGB View", cv::WINDOW_NORMAL);
    cv::setMouseCallback("RGB View", onMouse, nullptr);

    ros::Subscriber rgb_sub = nh.subscribe("/camera/color/image_raw", 1, rgbCallback);
    ros::Subscriber depth_sub = nh.subscribe("/camera/aligned_depth_to_color/image_raw", 1, depthCallback);
    ros::Subscriber cam_info_sub = nh.subscribe("/camera/color/camera_info", 1, camInfoCallback);

    ROS_INFO("Click on the RGB image to get pixel (u, v), RGB, normalized camera coordinates, and 3D camera coordinates.");

    ros::Rate rate(30);
    while (ros::ok()) {
        ros::spinOnce();
        rate.sleep();
    }

    cv::destroyAllWindows();
    return 0;
}
