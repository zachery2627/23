#include <vector>
#include <algorithm>

#include "debug.h"
#include "image_utils.h"


std::vector<int> find_peaks (const std::vector<int>& data, int min_neighbours)
{
  std::vector<int> peak_locations;

  // start with a peak at zero (this will be overwritten later if appropriate):
  peak_locations.push_back (0);

  // loop over all image values, and update last peak if within min_neighbours:
  for (int n = 1; n < data.size(); n++) {
    if (n-peak_locations.back() <= min_neighbours) {
      // if we find a higher value than the last peak within the min_neighbours
      // region, update the last peak:
      if (data[n] > data[peak_locations.back()])
        peak_locations.back() = n;
    }
    // if outside the min_neighbours region, add a new peak if larger than the
    // previous value:
    else if (data[n] > data[n-1])
      peak_locations.push_back (n);
  }

  if (debug::verbose_mode) {
    debug::log ("peaks found at:");
    for (auto x : peak_locations)
      debug::log (std::format ("    {}: {}", x, data[x]));
  }
  return peak_locations;
}







void sort_peaks (std::vector<int>& peak_locations, const std::vector<int>& data)
{

  // declare local struct to perform less-than comparison, for use in std::sort():
  struct ComparePeaks
  {
    const std::vector<int>& data;
    bool operator() (int p1, int p2) const {
      // note: opposite meaning as we want to sort in decreasing order
      return data[p2] < data[p1];
    }
  };

  std::sort (peak_locations.begin(), peak_locations.end(), ComparePeaks ({ data }));

  if (debug::verbose_mode) {
    debug::log ("peaks sorted in decreasing value order:");
    for (auto x : peak_locations)
      debug::log (std::format ("    {}: {}", x, data[x]));
  }
}
