#include <iostream>
#include <opencv2/opencv.hpp>
#include <thread>
#include <chrono>
#include <filesystem>
extern "C" {
    #include <libavformat/avformat.h>
    #include <libavcodec/avcodec.h>
    #include <libswscale/swscale.h>
    #include <libavutil/avutil.h>
    #include <libavutil/imgutils.h>
    #include <libavutil/error.h>
}
int main() {
    try {
        

        const char ASCII_CHARS[] = " .:-=+*#%1";
        const int NUM_ASCII_CHARS = 10;

        std::cout << "Hello, OpenCV!" << std::endl;
        std::cout << "test" << std::endl;

        // convert video to images
        std::string video_path = "bad_apple.mp4";
        std::cout << "Opening video: " << video_path << std::endl;
        AVFormatContext* format_context = nullptr;
        int ret = avformat_open_input(&format_context, video_path.c_str(), nullptr, nullptr);
        if (ret != 0) {
            char errbuf[1024];
            av_strerror(ret, errbuf, sizeof(errbuf));
            std::cerr << "Failed to open video: " << errbuf << std::endl;
            return 1;
        }
        if (avformat_find_stream_info(format_context, nullptr) < 0) {
            std::cerr << "Could not find stream info" << std::endl;
            return 1;
        }
        int video_stream_index = -1;
        for (int i = 0; i < format_context->nb_streams; ++i) {
            if (format_context->streams[i]->codecpar->codec_type == AVMEDIA_TYPE_VIDEO) {
                video_stream_index = i;
                break;
            }
        }
        if (video_stream_index == -1) {
            std::cerr << "No video stream found" << std::endl;
            return 1;
        }

        AVCodecParameters* codecpar = format_context->streams[video_stream_index]->codecpar;
        const AVCodec* codec = avcodec_find_decoder(codecpar->codec_id);
        if (!codec) {
            std::cerr << "Codec not found" << std::endl;
            return 1;
        }
        AVCodecContext* codec_context = avcodec_alloc_context3(codec);
        if (!codec_context) {
            std::cerr << "Could not allocate codec context" << std::endl;
            return 1;
        }
        if (avcodec_parameters_to_context(codec_context, codecpar) < 0) {
            std::cerr << "Could not copy codec parameters" << std::endl;
            return 1;
        }
        if (avcodec_open2(codec_context, codec, nullptr) < 0) {
            std::cerr << "Could not open codec" << std::endl;
            return 1;
        }
        AVFrame* frame = av_frame_alloc();
        AVPacket* packet = av_packet_alloc();
        SwsContext* sws_context = sws_getContext(codec_context->width, codec_context->height, codec_context->pix_fmt,
                                                 codec_context->width, codec_context->height, AV_PIX_FMT_RGB24,
                                                 SWS_BILINEAR, nullptr, nullptr, nullptr);
        AVFrame* rgb_frame = av_frame_alloc();
        rgb_frame->format = AV_PIX_FMT_RGB24;
        rgb_frame->width = codec_context->width;
        rgb_frame->height = codec_context->height;
        av_image_alloc(rgb_frame->data, rgb_frame->linesize, codec_context->width, codec_context->height, AV_PIX_FMT_RGB24, 32);

        int frame_count = 0;
        while (av_read_frame(format_context, packet) >= 0) {
            if (packet->stream_index == video_stream_index) {
                if (avcodec_send_packet(codec_context, packet) >= 0) {
                    while (avcodec_receive_frame(codec_context, frame) >= 0) {
                        sws_scale(sws_context, frame->data, frame->linesize, 0, codec_context->height, rgb_frame->data, rgb_frame->linesize);
                        cv::Mat img(codec_context->height, codec_context->width, CV_8UC3, rgb_frame->data[0], rgb_frame->linesize[0]);
                        int current_frame = frame_count;
                        std::string frame_filename = "frame_" + std::to_string(current_frame) + ".png";
                        cv::imwrite(frame_filename, img);
                        
                        // Process the image to ASCII art
                        cv::Mat gray;
                        cv::cvtColor(img, gray, cv::COLOR_BGR2GRAY);
                        cv::resize(gray, gray, cv::Size(90, 45), 0, 0, cv::INTER_AREA);

                        std::string ascii_art = "";
                        for (int j = 0; j < gray.rows; ++j) {
                            for (int i = 0; i < gray.cols; ++i) {
                                int pixel_value = static_cast<int>(gray.at<uchar>(j, i));
                                int ascii_index = pixel_value * NUM_ASCII_CHARS / 256;
                                ascii_art += ASCII_CHARS[ascii_index];
                            }
                            ascii_art += "\n";
                        }

                        std::cout << "\033[2J\033[H" << ascii_art << std::flush;
                        std::this_thread::sleep_for(std::chrono::milliseconds(33));  // ~30 fps
                        
                        // Delete the previous image
                        std::filesystem::remove(frame_filename);
                        
                        frame_count++;
                    }
                }
            }
            av_packet_unref(packet);
        }
        std::cout << "Processed " << frame_count << " frames" << std::endl;

        return 0;

    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
        return 1;
    }
}