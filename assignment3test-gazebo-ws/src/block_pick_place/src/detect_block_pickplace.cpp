#include <ros/ros.h>
#include <sensor_msgs/Image.h>
#include <cv_bridge/cv_bridge.h>
#include <opencv2/opencv.hpp>
#include <geometry_msgs/Point.h>

class BlockDetector
{
public:
    BlockDetector()
    {
        image_sub_ = nh_.subscribe("/overhead_camera/image_raw", 1, &BlockDetector::imageCallback, this);
        block_pub_ = nh_.advertise<geometry_msgs::Point>("block_position", 1);
        cv::namedWindow("Camera View");
    }

    ~BlockDetector()
    {
        cv::destroyWindow("Camera View");
    }

    // doing linear mapping for simulation:
    void pixelToWorld(int cx, int cy, double& wx, double& wy)
    {
        // Calibration values from my measurements at 2 different points:
        int cx1 = 395, cy1 = 237;
        int cx2 = 245, cy2 = 208;
        double x1 = 0.508578, y1 = -0.215704;
        double x2 = 0.590584, y2 = 0.210591;

        // Linear mapping for x
        wx = x1 + (x2 - x1) * ((cx - cx1) / double(cx2 - cx1));
        // Linear mapping for y
        wy = y1 + (y2 - y1) * ((cy - cy1) / double(cy2 - cy1));
    }



    void imageCallback(const sensor_msgs::ImageConstPtr& msg)
    {
        cv_bridge::CvImagePtr cv_ptr;
        try
        {
            cv_ptr = cv_bridge::toCvCopy(msg, "bgr8");
        }
        catch (cv_bridge::Exception& e)
        {
            ROS_ERROR("cv_bridge exception: %s", e.what());
            return;
        }

        cv::Mat img = cv_ptr->image;
        cv::Mat mask;
        cv::inRange(img, cv::Scalar(200,200,200), cv::Scalar(255,255,255), mask);
        std::vector<std::vector<cv::Point> > contours;
        cv::findContours(mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

        if (!contours.empty())
        {
            size_t largest_contour_index = 0;
            double largest_area = 0;
            for (size_t i = 0; i < contours.size(); ++i)
            {
                double area = cv::contourArea(contours[i]);
                if (area > largest_area)
                {
                    largest_area = area;
                    largest_contour_index = i;
                }
            }
            cv::Moments M = cv::moments(contours[largest_contour_index]);
            if (M.m00 > 0)
            {
                int cx = int(M.m10 / M.m00);
                int cy = int(M.m01 / M.m00);
                cv::circle(img, cv::Point(cx, cy), 10, cv::Scalar(0,0,255), -1);

                // Simple pixel-to-world mapping
                double wx, wy;
                pixelToWorld(cx, cy, wx, wy);

                geometry_msgs::Point block_pos;
                block_pos.x = wx;
                block_pos.y = wy;
                block_pos.z = 0.055; // Table height + half block height (adjust as needed)
                block_pub_.publish(block_pos);

                ROS_INFO("Block at pixel: (%d, %d) -> world: (%.3f, %.3f, %.3f)", cx, cy, wx, wy, block_pos.z);
            }
        }

        cv::imshow("Camera View", img);
        cv::waitKey(1);
    }

private:
    ros::NodeHandle nh_;
    ros::Subscriber image_sub_;
    ros::Publisher block_pub_;
};

int main(int argc, char** argv)
{
    ros::init(argc, argv, "detect_block_pickplace");
    BlockDetector bd;
    ros::spin();
    return 0;
}
