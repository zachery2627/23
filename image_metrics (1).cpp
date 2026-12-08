#include <iostream>
#include <stdexcept>
#include <format>

#include "debug.h"
#include "image.h"
#include "image_utils.h"
#include "image_stats.h"
#include "report.h"


int main (int argc, char* argv[])
{
  debug::set_verbose_mode (argc, argv);

  if (argc != 3) { // <- adjust as required
    std::cerr <<
      "ERROR: invalid number of arguments.\n\n"
      "Command usage:\n\n"
      "   image_metrics [options] input_image report_file\n\n"
      "use -v option to enable verbose mode\n\n";
    return 1;
  }


  try {
    // main processing block:

    Image<int> image (argv[1]);

    auto histogram = compute_histogram (image);
    auto peaks = find_peaks (histogram, 10);
    sort_peaks (peaks, histogram);
    auto threshold = find_valley (histogram, peaks[0], peaks[1]);

    auto mask = image > threshold;
    if (debug::verbose_mode)
      termviz::imshow (termviz::magnify (mask, 2), 0, 1);

    auto masked_image = image * mask;
    if (debug::verbose_mode)
      termviz::imshow (termviz::magnify (masked_image, 2), 0, 255);

    auto cell_area = pixel_count (mask);
    auto mean_value = image_mean (image, mask);
    auto variance = image_variance (image, mask);

    write_report (argv[2], threshold, cell_area, mean_value, variance);

    // end of main processing block
  }
  catch (std::exception& err) {
    // if any exceptions were thrown, we can handle them here:
    std::cerr << "ERROR: " << err.what() << " - aborting\n";
    return 1;
  }
  catch (...) { // <- the catch-all handler
    std::cerr << "ERROR: exception of unknown type was thrown - aborting\n";
    return 1;
  }

  return 0;
}
