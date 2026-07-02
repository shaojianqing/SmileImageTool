#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>

#include "common/common.h"
#include "common/constant.h"
#include "memory/memory.h"
#include "logger/logger.h"
#include "printer/printer.h"
#include "filesys/filesys.h"

#define PARAMETER_COUNT     4
#define PPM_HEADER_LENGTH   64
#define CIFAR_IMAGE_SIZE    3073
#define CIFAR_PIXEL_SIZE    3

static char *classification[10];

static void initClassification();

int main(int argc, char **argv) {
    
    initLoggerConfig();
    initClassification();

    if (argc != PARAMETER_COUNT) {
        printMessage(RED, "input parameters are not as expected!");
        return -1;
    }

    char *imageIndexStr = argv[1];
    char *sourceFilepath = argv[2];
    char *destinationFiledir = argv[3];

    File *sourceImageFile = openFile(sourceFilepath, O_RDONLY);
    long long fileSize = getFileSize(sourceImageFile);
    byte *batchImageBuffer = readByteBuffer(sourceImageFile);
    closeFile(sourceImageFile);

    int width = 32, height = 32;
    int imageIndex = atoi(imageIndexStr);
    int labelIndex = (imageIndex-1)*CIFAR_IMAGE_SIZE;
    byte labelPosition = batchImageBuffer[labelIndex];
    char *labelName = classification[labelPosition];

    char destinationFilepath[256];
    int pathCount = sprintf(destinationFilepath, "%s/%d-%s.ppm", destinationFiledir, imageIndex, labelName);
    destinationFilepath[pathCount] = 0;

    File *destinationFile = openFile(destinationFilepath, O_CREAT|O_WRONLY|O_TRUNC);

    char headerBuffer[PPM_HEADER_LENGTH];
    long count = sprintf(headerBuffer, "P6\n%d %d\n255\n", width, height);

    bool success = writeByteBuffer(destinationFile, (byte*)headerBuffer, count);
    if (!success) {
        printMessage(RED, "PPM image header write error!");
        return -1;
    }
    
    int bodySize = width*height*CIFAR_PIXEL_SIZE;
    byte *bodyBuffer = (byte*)allocate(bodySize);
    int startIndex = (imageIndex-1)*CIFAR_IMAGE_SIZE + 1;
    for (int i=0;i<height;++i) {
        for (int j=0;j<width;++j) {

            byte red = batchImageBuffer[startIndex + i*width + j];
            byte green = batchImageBuffer[startIndex + i*width + j + width*height];
            byte blue = batchImageBuffer[startIndex + i*width + j + width*height*2];

            bodyBuffer[(i*width + j)*CIFAR_PIXEL_SIZE] = red;
            bodyBuffer[(i*width + j)*CIFAR_PIXEL_SIZE + 1] = green;
            bodyBuffer[(i*width + j)*CIFAR_PIXEL_SIZE + 2] = blue;
        }
    }

    success = writeByteBuffer(destinationFile, (byte*)bodyBuffer, bodySize);
    if (!success) {
        printMessage(RED, "PPM image body write error!");
        return -1;
    }

    closeFile(destinationFile);
    return 0;
}

static void initClassification() {
    classification[0] = "airplane";
    classification[1] = "automobile";
    classification[2] = "bird";
    classification[3] = "cat";
    classification[4] = "deer";
    classification[5] = "dog";
    classification[6] = "frog";
    classification[7] = "horse";
    classification[8] = "ship";
    classification[9] = "truck";
}