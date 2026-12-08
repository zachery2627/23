#include "image.h"
#include "image_stats.h"

int pixel_count (const Image<MaskType>& mask)
{
  int count = 0;
  for (int j = 0; j < mask.height(); j++)
    for (int i = 0; i < mask.width(); i++)
      if (mask(i,j))
        count++;
  return count;
}


