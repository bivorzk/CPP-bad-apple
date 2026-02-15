#include <iostream>
#include <opencv2/opencv.hpp>

int main() {
    std::cout << "Hello, OpenCV!" << std::endl;

    // Create a simple image (black background with a white circle)
    cv::Mat image = cv::Mat::zeros(400, 400, CV_8UC3);
    cv::circle(image, cv::Point(200, 200), 100, cv::Scalar(255, 255, 255), -1);

    // Display the image
    cv::imshow("Bad Apple", image);
    cv::waitKey(0);

    return 0;
}