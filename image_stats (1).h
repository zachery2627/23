#pragma once

#include "image.h"
#include "debug.h"

// count number of pixels in mask:
int pixel_count (const Image<MaskType>& mask);


// compute mean of signal considering only pixels in mask:
template <typename T>
double image_mean (const Image<T>& image, const Image<MaskType>& mask)
{
  double sum = 0.0;

  for (int j = 0; j < image.height(); j++)
    for (int i = 0; i < image.width(); i++)
      if (mask(i,j))
        sum += image(i,j);

  return sum / pixel_count (mask);
}



// compute variance of signal considering only pixels in mask:
template <typename T>
double image_variance (const Image<T>& image, const Image<MaskType>& mask)
{
  double sum = 0.0;
  const double mean = image_mean (image, mask);

  for (int j = 0; j < image.height(); j++)
    for (int i = 0; i < image.width(); i++)
      if (mask(i,j))
        sum += std::pow (image(i,j)-mean, 2.0);

  return sum / pixel_count (mask);
}


