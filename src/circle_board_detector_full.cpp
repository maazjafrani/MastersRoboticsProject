#include <opencv2/opencv.hpp>
#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <ros/ros.h>
#include <std_msgs/Int32MultiArray.h>
#include <sensor_msgs/Image.h>
#include <cv_bridge/cv_bridge.h>

const int ROWS = 6;
const int COLS = 7;

enum Chip {
    EMPTY  = 0,
    RED    = 1,
    YELLOW = 2,
    BLUE   = 3
};

cv::Scalar lower_red1(0,100,100), upper_red1(10,255,255);
cv::Scalar lower_red2(160,100,100), upper_red2(179,255,255);
cv::Scalar lower_yellow(20,100,100), upper_yellow(35,255,255);
cv::Scalar lower_blue(80, 80, 50), upper_blue(130, 255, 255);

std::string chipToString(Chip chip) {
    switch(chip){
        case RED:    return "1";
        case YELLOW: return "2";
        case BLUE:   return "3";
        default:     return "0";
    }
}

Chip classifyColor(const cv::Mat& img, const cv::Point& center, int radius) {
    int r = std::max(5, radius/3);
    cv::Rect roi(center.x-r, center.y-r, 2*r, 2*r);
    roi &= cv::Rect(0,0,img.cols,img.rows);

    cv::Mat patch = img(roi), hsv;
    cv::cvtColor(patch, hsv, cv::COLOR_BGR2HSV);
    cv::Mat m1,m2,my, mb;
    cv::inRange(hsv, lower_red1, upper_red1, m1);
    cv::inRange(hsv, lower_red2, upper_red2, m2);
    cv::inRange(hsv, lower_yellow, upper_yellow, my);
    cv::inRange(hsv, lower_blue, upper_blue, mb);

    int redCount    = cv::countNonZero(m1)+cv::countNonZero(m2);
    int yellowCount = cv::countNonZero(my);
    int blueCount   = cv::countNonZero(mb);
    int thr         = patch.total()/4;
    if(redCount>thr)    return RED;
    if(yellowCount>thr) return YELLOW;
    if(blueCount > thr)   return BLUE;
    return EMPTY;
}

cv::Mat whiteBalanceGrayWorld(const cv::Mat& input) { //so that the white background doesnt gets recognized as blue
    std::vector<cv::Mat> channels;
    cv::split(input, channels);

    double avgR = cv::mean(channels[2])[0];
    double avgG = cv::mean(channels[1])[0];
    double avgB = cv::mean(channels[0])[0];

    double avgGray = (avgR + avgG + avgB) / 3.0;

    channels[2] = channels[2] * (avgGray / avgR);
    channels[1] = channels[1] * (avgGray / avgG);
    channels[0] = channels[0] * (avgGray / avgB);

    cv::Mat result;
    cv::merge(channels, result);
    return result;
}

void processBoardImage(const cv::Mat& img, ros::Publisher& board_pub) {
    ROS_INFO("[circle_board_detector_full] Starting board detection...");
    Chip state[ROWS][COLS] = {};

    // Blau-Maske
    cv::Mat hsv, blueMask;
    cv::cvtColor(img, hsv, cv::COLOR_BGR2HSV);
    cv::inRange(hsv, lower_blue, upper_blue, blueMask);

    cv::morphologyEx(blueMask, blueMask, cv::MORPH_CLOSE,
                     cv::getStructuringElement(cv::MORPH_RECT, {9, 9}));
    cv::morphologyEx(blueMask, blueMask, cv::MORPH_OPEN,
                     cv::getStructuringElement(cv::MORPH_RECT, {9, 9}));

    std::vector<std::vector<cv::Point>> contours;
    cv::findContours(blueMask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

    // Robustere Brett-Erkennung
    int selectedIdx = -1;
    double bestScore = 0.0;
    std::vector<cv::Point> bestApprox;

    for (int i = 0; i < contours.size(); ++i) {
        std::vector<cv::Point> approx;
        cv::approxPolyDP(contours[i], approx, 0.04 * cv::arcLength(contours[i], true), true);

        if (approx.size() < 4) continue;

        cv::Rect rect = cv::boundingRect(approx);
        double area = cv::contourArea(contours[i]);

        if (area < 10000 || area > img.cols * img.rows * 0.9) continue;

        float aspectRatio = float(rect.width) / float(rect.height);
        if (aspectRatio < 0.8 || aspectRatio > 1.6) continue;

        double score = area * (1.0 - std::abs(aspectRatio - (7.0 / 6.0)));

        if (score > bestScore) {
            bestScore = score;
            selectedIdx = i;
            bestApprox = approx;
        }
    }

    // if (selectedIdx < 0) {
    //     std::cerr << "Fallback: Rechteck nicht erkannt – nutze größte Bounding Box\n";
    //     int maxIdx = -1;
    //     double maxArea = 0;
    //     for (int i = 0; i < contours.size(); ++i) {
    //         double area = cv::contourArea(contours[i]);
    //         if (area > maxArea) {
    //             maxArea = area;
    //             maxIdx = i;
    //         }
    //     }
    //     if (maxIdx < 0) {
    //         std::cerr << "Keine gültige Kontur gefunden.\n";
    //         return 1;
    //     }
    //     cv::Rect boardRect = cv::boundingRect(contours[maxIdx]) & cv::Rect(0, 0, img.cols, img.rows);
    //     img = img(boardRect).clone();
    // } else {
    //     std::sort(bestApprox.begin(), bestApprox.end(), [](const cv::Point& a, const cv::Point& b) {
    //         return a.y < b.y || (a.y == b.y && a.x < b.x);
    //     });
    //     if (bestApprox[0].x > bestApprox[1].x) std::swap(bestApprox[0], bestApprox[1]);
    //     if (bestApprox[2].x < bestApprox[3].x) std::swap(bestApprox[2], bestApprox[3]);

    //     std::vector<cv::Point2f> src = {
    //         bestApprox[0], bestApprox[1], bestApprox[3], bestApprox[2]
    //     };
    //     float width = 700, height = 600;
    //     std::vector<cv::Point2f> dst = {
    //         {0,0}, {width-1,0}, {width-1,height-1}, {0,height-1}
    //     };

    //     cv::Mat transform = cv::getPerspectiveTransform(src, dst);
    //     cv::Mat board;
    //     cv::warpPerspective(img, board, transform, cv::Size(width, height));
    //     img = board.clone();
    // }

    // Vorbereitung für Kreiserkennung
    cv::Mat boardGray, boardBlur;
    cv::cvtColor(img, boardGray, cv::COLOR_BGR2GRAY);
    cv::equalizeHist(boardGray, boardGray);
    cv::GaussianBlur(boardGray, boardBlur, cv::Size(11,11), 3);

    std::vector<cv::Vec3f> circles;
    cv::HoughCircles(boardBlur, circles, cv::HOUGH_GRADIENT,
                     1.0, 50, 100, 15, 24, 56);
    std::cout << "Hough-Kreise: " << circles.size() << std::endl;

    if (circles.size() < 42) {
        std::cout << "Nutze erweiterten Fallback (adaptive Methoden)…\n";
        std::vector<cv::Vec3f> foundCircles;

        auto extractCirclesFrom = [&](const cv::Mat& src, const std::string& label) {
            cv::Mat gray, bin;
            if (src.channels() == 3)
                cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
            else
                gray = src.clone();

            cv::equalizeHist(gray, gray);
            cv::adaptiveThreshold(gray, bin, 255,
                                  cv::ADAPTIVE_THRESH_MEAN_C, cv::THRESH_BINARY_INV,
                                  15, 10);

            cv::morphologyEx(bin, bin, cv::MORPH_OPEN,
                             cv::getStructuringElement(cv::MORPH_ELLIPSE, {5,5}));

            std::vector<std::vector<cv::Point>> ct;
            cv::findContours(bin, ct, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

            for (const auto& c : ct) {
                double area = cv::contourArea(c);
                if (area < 800) continue;
                double peri = cv::arcLength(c, true);
                double roundness = 4 * M_PI * area / (peri * peri);
                if (roundness < 0.6) continue;

                cv::Moments m = cv::moments(c);
                int cx = int(m.m10 / m.m00);
                int cy = int(m.m01 / m.m00);
                float r = std::sqrt(area / M_PI);
                foundCircles.push_back(cv::Vec3f(cx, cy, r));
            }
        };

        extractCirclesFrom(img, "Original");
        extractCirclesFrom(boardGray, "Gray");

        std::vector<cv::Vec3f> uniqueCircles;
        for (const auto& c : foundCircles) {
            bool isDuplicate = false;
            for (const auto& u : uniqueCircles) {
                float dist = std::sqrt(std::pow(c[0]-u[0],2) + std::pow(c[1]-u[1],2));
                if (dist < 15) {
                    isDuplicate = true;
                    break;
                }
            }
            if (!isDuplicate)
                uniqueCircles.push_back(c);
        }

        circles = uniqueCircles;
        std::cout << "Kontur-Kreise (gesamt): " << circles.size() << std::endl;
    }

    if (circles.size() != 42) {
        std::cerr << "Es wurden " << circles.size() << " Kreise erkannt (sollten 42 sein).\n";
    }

    std::sort(circles.begin(), circles.end(),
              [](const cv::Vec3f& a, const cv::Vec3f& b){
                  return a[1] < b[1];
              });

    for (int r = 0; r < ROWS; ++r) {
        std::vector<cv::Vec3f> row(circles.begin() + r * COLS, circles.begin() + (r + 1) * COLS);
        std::sort(row.begin(), row.end(), [](const cv::Vec3f& a, const cv::Vec3f& b) {
            return a[0] < b[0];
        });

        for (int c = 0; c < COLS; ++c) {
            cv::Point cen(cvRound(row[c][0]), cvRound(row[c][1]));
            int rad = cvRound(row[c][2]);
            state[r][c] = classifyColor(img, cen, rad);
            cv::circle(img, cen, rad, {255,255,255}, 2);
            cv::putText(img, chipToString(state[r][c]),
                        {cen.x - rad / 2, cen.y + rad / 2},
                        cv::FONT_HERSHEY_SIMPLEX, 0.6, {0, 0, 0}, 2);
        }
    }

    // After drawing detected circles and annotating the image:
    std::string save_path = "/tmp/board_detected_circles.jpg";
    if (cv::imwrite(save_path, img)) {
        ROS_INFO("[circle_board_detector_full] Saved annotated board image to %s", save_path.c_str());
    } else {
        ROS_WARN("[circle_board_detector_full] Failed to save annotated board image to %s", save_path.c_str());
    }

    ROS_INFO("[circle_board_detector_full] Board detection finished. Publishing result...");
    std_msgs::Int32MultiArray board_msg;
    board_msg.data.resize(ROWS * COLS);
    for(int r=0;r<ROWS;++r)
        for(int c=0;c<COLS;++c)
            board_msg.data[r*COLS + c] = int(state[r][c]);
    board_pub.publish(board_msg);
    ROS_INFO("[circle_board_detector_full] Published detected board state.");
}

void imageCallback(const sensor_msgs::ImageConstPtr& msg, ros::Publisher* board_pub) {
    ROS_INFO("[circle_board_detector_full] Received image for board detection.");
    try {
        cv::Mat img = cv_bridge::toCvShare(msg, "bgr8")->image.clone();
        processBoardImage(img, *board_pub);
    } catch (cv_bridge::Exception& e) {
        ROS_ERROR("[circle_board_detector_full] cv_bridge exception: %s", e.what());
    }
}

int main(int argc, char** argv) {
    ros::init(argc, argv, "circle_board_detector_full");
    ros::NodeHandle nh;
    ros::Publisher board_pub = nh.advertise<std_msgs::Int32MultiArray>("detected_board_state", 1);
    ros::Subscriber img_sub = nh.subscribe<sensor_msgs::Image>("board_image_for_detection", 1, boost::bind(imageCallback, _1, &board_pub));
    ROS_INFO("[circle_board_detector_full] Node started. Waiting for images...");
    ros::spin();
    return 0;
}
