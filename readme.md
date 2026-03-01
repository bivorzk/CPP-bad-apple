
## Video to ASCII Converter

This project is a **video to ASCII converter** written in C++. It converts video files into ASCII art representations.

### Usage
1. **Place your video file** inside the `build` folder.
2. **Build and run** the project using your preferred C++ build system (CMake is recommended).
3. The program will process the video and output ASCII art frames.

### Requirements
- **C++ Compiler** (e.g., g++, MSVC, CLANG)
- **CMake** (for building the project)
- **OpenCV** (for video processing)
- **FFmpeg** (for handling video files) 

### Setup
1. Install [OpenCV](https://opencv.org/) and [FFmpeg](https://ffmpeg.org/) on your system.
2. Make sure both are available in your system's PATH.
3. Clone or download this repository.
4. Build the project:
	```sh
	cd build
	cmake ..
	cmake --build .
	```
5. Place your video file in the `build` folder.
6. write the correct path for your file inside main.cpp line 25 
```        
std::string video_path = "bad_apple.mp4";
 ```

6. Run the executable generated in the `build` folder.

### Example

For an example usage of this app I have a youtube video where I converted Bad Apple into it:

[Bad Apple (YouTube)](https://www.youtube.com/watch?v=8BNwMgX0u-8)


### Notes
- Only videos placed in the `build` folder will be processed.
- Make sure all dependencies are installed and accessible.

---
**Tools needed:**
- FFmpeg
- OpenCV
- C++
