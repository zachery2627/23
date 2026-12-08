#include <fstream>
#include <stdexcept>

#include "debug.h"
#include "report.h"


void write_report (const std::string& filename, int threshold, int area, double mean, double var)
{
  debug::log ("writing report to file \"" + filename + "\"...");

  std::ofstream outfile (filename);
  if (!outfile)
    throw std::runtime_error ("failed to open output report file \"" + filename + "\"");

  outfile << "Optimal Threshold Calculated: " << threshold << "\n";
  outfile << "Total Cell Area: " << area << " pixels\n";
  outfile << "Mean Intensity: " << mean << "\n";
  outfile << "Variance: " << var << "\n";

  debug::log ("report written successfully");
}
