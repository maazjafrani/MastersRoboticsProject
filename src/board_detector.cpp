// #include <opencv2/opencv.hpp>
// #include <iostream>
// #include <fstream>
// #include <vector>
// #include <algorithm>
// #include <cmath>
// #include <ros/ros.h>
// #include <std_msgs/Int32MultiArray.h>
// #include <sensor_msgs/Image.h>
// #include <cv_bridge/cv_bridge.h>
// #include <ros/package.h>

// const int ROWS = 6;
// const int COLS = 7;

// enum Chip {
//     EMPTY  = 0,
//     RED    = 1,
//     YELLOW = 2,
//     BLUE   = 3
// };

// cv::Scalar lower_red1(0,100,100), upper_red1(10,255,255);
// cv::Scalar lower_red2(160,100,100), upper_red2(179,255,255);
// cv::Scalar lower_yellow(20,100,100), upper_yellow(35,255,255);
// cv::Scalar lower_blue(80, 80, 50), upper_blue(130, 255, 255);

// std::string chipToString(Chip chip) {
//     switch(chip){
//         case RED:    return "1";
//         case YELLOW: return "2";
//         case BLUE:   return "3";
//         default:     return "0";
//     }
// }

// Chip classifyColor(const cv::Mat& img, const cv::Point& center, int radius) {
//     int r = std::max(5, radius/3);
//     cv::Rect roi(center.x-r, center.y-r, 2*r, 2*r);
//     roi &= cv::Rect(0,0,img.cols,img.rows);

//     cv::Mat patch = img(roi), hsv;
//     cv::cvtColor(patch, hsv, cv::COLOR_BGR2HSV);
//     cv::Mat m1,m2,my, mb;
//     cv::inRange(hsv, lower_red1, upper_red1, m1);
//     cv::inRange(hsv, lower_red2, upper_red2, m2);
//     cv::inRange(hsv, lower_yellow, upper_yellow, my);
//     cv::inRange(hsv, lower_blue, upper_blue, mb);

//     int redCount    = cv::countNonZero(m1)+cv::countNonZero(m2);
//     int yellowCount = cv::countNonZero(my);
//     int blueCount   = cv::countNonZero(mb);
//     int thr         = patch.total()/4;
//     if(redCount>thr)    return RED;
//     if(yellowCount>thr) return YELLOW;
//     if(blueCount > thr) return BLUE;
//     return EMPTY;
// }


// void processBoardImage(const cv::Mat& img, ros::Publisher& board_pub) {
//     ROS_INFO("[board_detector] Starting board detection (fixed grid)...");
//     Chip state[ROWS][COLS] = {};

//     // Fixed grid parameters (tune these for your board setup)
//     const int startX = 960, startY = 120;
//     const int stepX = -105, stepY = 100;
//     const int radius = 20;

//     for (int j = 0; j < ROWS; j++) {
//         for (int i = 0; i < COLS; i++) {
//             int cx = startX + stepX * i;
//             int cy = startY + stepY * j;
//             Chip chip = classifyColor(img, cv::Point(cx, cy), radius);
//             state[j][i] = chip;

//             // Draw patch region
//             int r = std::max(5, radius / 3);
//             cv::Rect roi(cx - r, cy - r, 2 * r, 2 * r);
//             roi &= cv::Rect(0, 0, img.cols, img.rows);
//             cv::rectangle(img, roi, cv::Scalar(255, 255, 255), 1);

//             // Show chip classification
//             cv::putText(img, chipToString(chip), cv::Point(cx - 10, cy + 5),
//                         cv::FONT_HERSHEY_SIMPLEX, 0.5, {0,255,0}, 1);
//             ROS_INFO("[board_detector] Classified chip at row %d, col %d as %s.", j, i, chipToString(chip).c_str());
//         }
//     }

//     std::string save_path = ros::package::getPath("connect4") + "/src/pics/robot_board_image.png";
//     if (cv::imwrite(save_path, img)) {
//         ROS_INFO("[board_detector] Saved annotated board image to %s", save_path.c_str());
//     } else {
//         ROS_WARN("[board_detector] Failed to save annotated board image to %s", save_path.c_str());
//     }

//     ROS_INFO("[board_detector] Board detection finished. Publishing result...");
//     std_msgs::Int32MultiArray board_msg;
//     board_msg.data.resize(ROWS * COLS);
//     for(int r=0; r<ROWS; ++r) {
//         for(int c=0; c<COLS; ++c) {
//             board_msg.data[r*COLS + c] = int(state[r][c]);
//             ROS_INFO("[board_detector] Board state at row %d, col %d: %d", r, c, int(state[r][c]));
//         }
//     }
//     board_pub.publish(board_msg);
//     ROS_INFO("[board_detector] Published detected board state.");

//     ROS_INFO("[board_detector] Board state matrix:");
//     for (int r = 0; r < ROWS; ++r) {
//         std::string row_str;
//         for (int c = 0; c < COLS; ++c) {
//             row_str += std::to_string(int(state[r][c])) + " ";
//         }
//         ROS_INFO("[board_detector] %s", row_str.c_str());
//     }
// }

// void imageCallback(const sensor_msgs::ImageConstPtr& msg, ros::Publisher* board_pub) {
//     ROS_INFO("[board_detector] Received image for board detection.");
//     try {
//         cv::Mat img = cv_bridge::toCvShare(msg, "bgr8")->image.clone();
//         processBoardImage(img, *board_pub);
//     } catch (cv_bridge::Exception& e) {
//         ROS_ERROR("[board_detector] cv_bridge exception: %s", e.what());
//     }
// }

// int main(int argc, char** argv) {
//     ros::init(argc, argv, "board_detector");
//     ros::NodeHandle nh;
//     ros::Publisher board_pub = nh.advertise<std_msgs::Int32MultiArray>("detected_board_state", 1);
//     ros::Subscriber img_sub = nh.subscribe<sensor_msgs::Image>("board_image_for_detection", 1, boost::bind(imageCallback, _1, &board_pub));
//     ROS_INFO("[board_detector] Node started. Waiting for images...");
//     ros::spin();
//     return 0;
// }

#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>
#include <cmath>
#include <ros/ros.h>
#include <std_msgs/Int32MultiArray.h>
#include <sensor_msgs/Image.h>
#include <cv_bridge/cv_bridge.h>
#include <ros/package.h>

const int ROWS = 6;
const int COLS = 7;

enum Chip {
    EMPTY  = 0,
    RED    = 1,
    YELLOW = 2,
    BLUE   = 3
};

// HSV color thresholds
cv::Scalar lower_red1(0, 100, 100), upper_red1(10, 255, 255);
cv::Scalar lower_red2(160, 100, 100), upper_red2(179, 255, 255);
cv::Scalar lower_yellow(20, 100, 100), upper_yellow(35, 255, 255);
cv::Scalar lower_blue(80, 80, 50), upper_blue(130, 255, 255);

Chip classifyColor(const cv::Mat& img, const cv::Point& center, int radius) {
    int r = std::max(5, radius);
    cv::Rect roi(center.x - r, center.y - r, 2 * r, 2 * r);
    roi &= cv::Rect(0, 0, img.cols, img.rows);

    cv::Mat patch = img(roi), hsv;
    cv::cvtColor(patch, hsv, cv::COLOR_BGR2HSV);

    cv::Mat m1, m2, my, mb;
    cv::inRange(hsv, lower_red1, upper_red1, m1);
    cv::inRange(hsv, lower_red2, upper_red2, m2);
    cv::inRange(hsv, lower_yellow, upper_yellow, my);
    cv::inRange(hsv, lower_blue, upper_blue, mb);

    int redCount = cv::countNonZero(m1) + cv::countNonZero(m2);
    int yellowCount = cv::countNonZero(my);
    int blueCount = cv::countNonZero(mb);
    int threshold = patch.total() / 4;

    if (redCount > threshold) return RED;
    if (yellowCount > threshold) return YELLOW;
    if (blueCount > threshold) return BLUE;
    return EMPTY;
}

cv::Rect detectBoard(const cv::Mat& img) {
    cv::Mat hsv, mask;
    cv::cvtColor(img, hsv, cv::COLOR_BGR2HSV);
    cv::inRange(hsv, lower_blue, upper_blue, mask);

    cv::erode(mask, mask, cv::Mat(), cv::Point(-1, -1), 2);
    cv::dilate(mask, mask, cv::Mat(), cv::Point(-1, -1), 2);

    std::vector<std::vector<cv::Point>> contours;
    cv::findContours(mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

    double maxArea = 0;
    cv::Rect maxRect;
    for (const auto& contour : contours) {
        cv::Rect rect = cv::boundingRect(contour);
        double area = cv::contourArea(contour);
        if (area > maxArea && rect.width > 100 && rect.height > 100) {
            maxArea = area;
            maxRect = rect;
        }
    }

    if (maxArea == 0) throw std::runtime_error("Board not found");
    return maxRect;
}

void processBoardImage(const cv::Mat& img, ros::Publisher& board_pub) {
    ROS_INFO("[board_detector] Starting board detection...");
    Chip state[ROWS][COLS] = {};

    cv::Mat img_copy = img.clone();
    cv::Rect fullBoard = detectBoard(img_copy);
    ROS_INFO("[board_detector] Detected board: x=%d y=%d w=%d h=%d", fullBoard.x, fullBoard.y, fullBoard.width, fullBoard.height);

    const double BOARD_HEIGHT_CM = 25.5;
    const double TOP_TRIM_CM = 2.5;
    const double BOTTOM_TRIM_CM = 6.5;
    const double SIDE_TRIM_LEFT_CM = 2.0;
    const double SIDE_TRIM_RIGHT_CM = 3.2;
    double pixelsPerCm = fullBoard.height / BOARD_HEIGHT_CM;

    int topTrimPx = static_cast<int>(pixelsPerCm * TOP_TRIM_CM);
    int bottomTrimPx = static_cast<int>(pixelsPerCm * BOTTOM_TRIM_CM);
    int leftTrimPx = static_cast<int>(pixelsPerCm * SIDE_TRIM_LEFT_CM);
    int rightTrimPx = static_cast<int>(pixelsPerCm * SIDE_TRIM_RIGHT_CM);

    cv::Rect trimmed = fullBoard;
    trimmed.y += topTrimPx;
    trimmed.height -= (topTrimPx + bottomTrimPx);
    trimmed.x += leftTrimPx;
    trimmed.width -= (leftTrimPx + rightTrimPx);

    double cellWidth = static_cast<double>(trimmed.width) / COLS;
    double cellHeight = static_cast<double>(trimmed.height) / ROWS;

    for (int row = 0; row < ROWS; ++row) {
        for (int col = 0; col < COLS ; ++col) {
            int cx = trimmed.x + static_cast<int>((col + 0.5) * cellWidth);
            int cy = trimmed.y + static_cast<int>((row + 0.5) * cellHeight);
            int r = static_cast<int>(std::min(cellWidth, cellHeight) * 0.1);

            Chip chip = classifyColor(img_copy, cv::Point(cx, cy), r);
            state[row][col] = chip;

            // Optional visualization
            cv::rectangle(img_copy, cv::Rect(cx - r, cy - r, 2 * r, 2 * r), cv::Scalar(255, 255, 255), 1);
        }
    }

     //Flip the board horizontally to match the expected orientation
     for (int r = 0; r < ROWS; ++r) {
        for (int c = 0; c < COLS / 2; ++c) {
            std::swap(state[r][c], state[r][COLS - 1 - c]);
        }
    }
    
    ROS_INFO("[board_detector] Board state matrix:");
    for (int r = 0; r < ROWS; ++r) {
        std::string row_str;
        for (int c = 0; c < COLS; ++c) {
            row_str += std::to_string(int(state[r][c])) + " ";
        }
        ROS_INFO("[board_detector] %s", row_str.c_str());
    }

    std_msgs::Int32MultiArray board_msg;
    board_msg.data.resize(ROWS * COLS);
    for (int r = 0; r < ROWS; ++r)
        for (int c = 0 ; c < COLS ; ++c)
            board_msg.data[r * COLS + c] = static_cast<int>(state[r][c]);

    board_pub.publish(board_msg);
    ROS_INFO("[board_detector] Board state published.");

    std::string save_path = ros::package::getPath("connect4") + "/src/pics/robot_board_image.png";
    if (cv::imwrite(save_path, img_copy)) {
        ROS_INFO("[board_detector] Annotated board image saved to %s", save_path.c_str());
    } else {
        ROS_WARN("[board_detector] Failed to save annotated image to %s", save_path.c_str());
    }
}

void imageCallback(const sensor_msgs::ImageConstPtr& msg, ros::Publisher* board_pub) {
    try {
        cv::Mat img = cv_bridge::toCvShare(msg, "bgr8")->image.clone();
        processBoardImage(img, *board_pub);
    } catch (cv_bridge::Exception& e) {
        ROS_ERROR("[board_detector] cv_bridge exception: %s", e.what());
    }
}

int main(int argc, char** argv) {
    ros::init(argc, argv, "board_detector");
    ros::NodeHandle nh;
    ros::Publisher board_pub = nh.advertise<std_msgs::Int32MultiArray>("/detected_board_state", 1);
    ros::Subscriber img_sub = nh.subscribe<sensor_msgs::Image>("/board_image_for_detection", 1, boost::bind(imageCallback, _1, &board_pub));
    ROS_INFO("[board_detector] Node initialized and waiting for images...");
    ros::spin();
    return 0;
}
