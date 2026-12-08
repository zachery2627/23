#pragma once

#include <vector>
#include <format>
#include <cmath>

#include <termviz.h>

#include "image.h"

// Compute histogram of image.
// This uses a simplistic approach, binning all values into integer-valued
// bins, and only considering non-negative values. A more comprehensive
// approach should determine the full range of values present and determine a
// suitable bin width, etc.
template <typename T> std::vector<int> compute_histogram (const Image<T>& image)
{
  debug::log (std::format ("computing histogram for image of size {}x{}", image.width(), image.height()));

  std::vector<int> histogram;
  for (int j = 0; j < image.height(); j++) {
    for (int i = 0; i < image.width(); i++) {
      // round to nearest in case T is not integer type, and clamp negative
      // values to zero:
      int value = std::max (0, static_cast<int> (std::round (image(i,j))));

      // resize histogram if necessary, initialising any new elements to zero:
      if (histogram.size() <= value)
        histogram.resize (value+1, 0);

      // increment frequency count for value encountered:
      histogram[value]++;
    }
  }

  debug::log (std::format ("histogram computed successfully - maximum intensity value is {}", histogram.size()-1));

  if (debug::verbose_mode)
    termviz::figure().plot (histogram);

  return histogram;
}



// find all peaks in the data vector, ensuring they are separated by at least
// min_neighbours:
std::vector<int> find_peaks (const std::vector<int>& data, int min_neighbours);



// sort peak locations in order of decreasing value, with values provided in
// the data vector.
void sort_peaks (std::vector<int>& peak_locations, const std::vector<int>& data);


// find minimum value in data vector, in the range between two indices
// provided.
template <typename T>
int find_valley (const std::vector<T>& data, int p1, int p2)
{
  // ensure the two ends of the range are in the right order for the subsequent
  // loop:
  if (p1 > p2)
    std::swap (p1, p2);

  int min_pos = p1;

  for (int n = p1+1; n <= p2; n++) {
    if (data[n] < data[min_pos])
      min_pos = n;
  }

  debug::log (std::format ("valley found at index {}", min_pos));

  return min_pos;
}


