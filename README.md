# Lab11_CPE2600
Lab11

Implementation Overview

`mandelmovie` extends the base `mandel` Mandelbrot set generator to render a sequence of 50 JPEG frameszooming into a chosen region of the Mandelbrot set by progressively scaling down the view width on each frame

Key parts of the implementation include:
* **Command-line parsing (`getopt`)**: Accepts `-n <num>` to set the maximum number of concurrent child processes allowed at any time 

* **Process spawning and concurrency control (`fork` / `wait`)**: The parent process spawns child processes up to the `-n` limit and calls `wait()` whenever the active child count reaches the cap and once all 50 frames have been launched so child processes do not overwhelm system resources.

* **Image rendering (`execl`)**: Each child process computes the scale and output filename for its assigned frame index and invokes `./mandel` with the corresponding `-x`, `-y`, `-s`, and `-o` arguments

* **Video assembly (`ffmpeg`)**: Once all 50 frames are generated, they can be stitched into a video file using `ffmpeg` (for example, `ffmpeg -framerate 10 -i frame_%03d.jpg mandel.mp4`)

### Building and Running

# Compile mandel and mandelmovie
gcc -o mandel mandel.c jpegrw.c -ljpeg -lm
gcc -o mandelmovie mandelmovie.c -lm

# Run benchmark for 1, 2, 5, 10, and 20 child processes
time ./mandelmovie -n 1
time ./mandelmovie -n 2
time ./mandelmovie -n 5
time ./mandelmovie -n 10
time ./mandelmovie -n 20

![Runtime Graph](ProcessesvsTime.png)
```[cite: 1]

Moving from 1 child process to 2 and 5 processes reduces total wall-clock time because independent Mandelbrot frames are computed concurrently across available CPU cores rather than sequentially

Once the number of concurrent child processes exceeds the number of available CPU cores, speedup flattens or slightly worsens due to OS scheduler context switching, contention for