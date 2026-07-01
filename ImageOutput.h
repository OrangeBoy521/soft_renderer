#pragma once

#ifndef IMAGEOUTPUT_H
#define IMAGEOUTPUT_H

#include <iostream>

class ImageOutput
{
public:
	ImageOutput() : imageWidth(2560), imageHeight(1440) {}
	ImageOutput(const int& width, const int& height) : imageWidth(width), imageHeight(height) {}

	void writeImage();

public:
	int imageWidth, imageHeight;
};

void ImageOutput::writeImage()
{
	std::cout << "P3\n" << imageWidth << " " << imageHeight << "\n255\n";
	for (int i = 0; i < imageWidth; i++)
	{
		for (int j = 0; j < imageHeight; j++)
		{
			int r = 255;
			int g = 0;
			int b = 0;


			std::cout << r << " " << g << " " << b << "\n";
		}
	}
}

#endif