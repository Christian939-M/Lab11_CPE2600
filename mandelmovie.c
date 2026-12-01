/*
 * Author: Christian Montoya
 * Date: 11/28
 * Section: 131
 * Compile instructions: gcc -o mandelmovie mandelmovie.c -lm
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>
#include <math.h>

void show_help() {
    printf("Use: mandelmovie [options]\n");
    printf("Options:\n");
    printf("  -n <num>    Number of child processes to allow concurrently (default=4)\n");
    printf("  -h          Show this help text\n");
}

int main(int argc, char *argv[]) {
    int num_children = 4;
    char c;

    while ((c = getopt(argc, argv, "n:h")) != -1) {
        switch (c) {
            case 'n':
                num_children = atoi(optarg);
                break;
            case 'h':
                show_help();
                exit(0);
            default:
                show_help();
                exit(1);
        }
    }

    int total_images = 50;
    int active_children = 0;
    int image_index = 0;

    // We will generate 50 images by zooming into an interesting coordinate
    // e.g., center: x = 0.286932, y = 0.014287, scaling down from 4.0
    double xcenter = 0.286932;
    double ycenter = 0.014287;
    
    while (image_index < total_images) {
        // If we have reached the max allowed concurrent children, wait for one to finish
        if (active_children >= num_children) {
            int status;
            pid_t pid = wait(&status);
            if (pid > 0) {
                active_children--;
            }
        }

        // Fork a new child process for the current image index
        pid_t pid = fork();
        if (pid < 0) {
            perror("fork failed");
            exit(1);
        } else if (pid == 0) {
            // Child process
            double scale = 4.0 *-0.95*image_index;
            // Simpler linear/exponential zoom calculation:
            double current_scale = 4.0 * pow(0.9, image_index); 
            
            char scale_str[64];
            char outfile[64];
            snprintf(scale_str, sizeof(scale_str), "%lf", current_scale);
            snprintf(outfile, sizeof(outfile), "frame_%03d.jpg", image_index);

            // Execute the mandel program
            execl("./mandel", "mandel", 
                  "-x", "0.286932", 
                  "-y", "0.014287", 
                  "-s", scale_str, 
                  "-o", outfile, 
                  (char *)NULL);
            
            perror("execl failed");
            exit(1);
        } else {
            // Parent process tracks the new child
            active_children++;
            image_index++;
        }
    }

    // Wait for all remaining child processes to finish
    while (active_children > 0) {
        int status;
        pid_t pid = wait(&status);
        if (pid > 0) {
            active_children--;
        }
    }

    printf("All %d images generated successfully.\n", total_images);
    return 0;
}