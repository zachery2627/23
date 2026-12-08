#pragma once

#include <vector>
#include <ostream>
#include <fstream>
#include <stdexcept>
#include <format>

#include <termviz.h>

#include "debug.h"

// The data type to use to store true/false values.
// Note using a Image<bool> does not work as it is not possible to take a
// reference to a single bit.
using MaskType = unsigned char;


// A template class to hold an image containing pixel of type T:
template <typename T> class Image {
  public:
    Image() = default;
    Image(const Image&) = default;
    Image (int w, int h) : m_data (w*h,0), m_width (w), m_height (h) { }
    Image (const std::string& filename);
    Image& operator= (const Image&) = default;

    int width () const { return m_width; }
    int height () const { return m_height; }

    T& operator() (int i, int j) { return m_data[i+m_width*j]; }
    const T& operator() (int i, int j) const { return m_data[i+m_width*j]; }

  private:
    std::vector<T> m_data;
    int m_width = 0, m_height = 0;
};




// return an image set to zero or one if the pixel intensity is greater than
// value. The image returned is of type unsigned char, which is the smallest
// (8 bit)  integer that can be reasonably handled.
//
template <typename T>
Image<MaskType> operator> (const Image<T>& image, T value)
{
  Image<MaskType> mask (image.width(), image.height());
  for (int j = 0; j < image.height(); j++)
    for (int i = 0; i < image.width(); i++)
      mask(i,j) = image(i,j) > value;
  return mask;
}

// multiply two images pixel-by-pixel. The two image can be of different types. This
// returns an image of the same type as the first argument.
template <typename T, typename T2>
Image<T> operator* (const Image<T>& image, const Image<T2>& image2)
{
  if (image.width() != image2.width() || image.height() != image2.height())
    throw std::runtime_error ("dimensions of operands do not match in multiply operation");

  Image<T> product (image.width(), image.height());
  for (int j = 0; j < image.height(); j++)
    for (int i = 0; i < image.width(); i++)
      product(i,j) = image(i,j) * image2(i,j);

  return product;
}










template <typename T> Image<T>::Image (const std::string& filename)
{
  debug::log ("opening image file \"" + filename + "\"...");
  std::ifstream infile (filename);
  if (!infile)
    throw std::runtime_error ("failed to open image file \"" + filename + "\"");

  infile >> m_width >> m_height;
  debug::log (std::format ("found image of size {}x{}", m_width, m_height));

  T value;
  while (infile >> value)
    m_data.push_back (value);

  if (m_data.size() != m_width*m_height)
    throw std::runtime_error ("number of pixel values does not match image dimensions");

  debug::log ("image \"" + filename + "\" read successfully");

  // if running in debug mode, display the image:
  if (debug::verbose_mode)
    termviz::imshow (termviz::magnify (*this, 2), 0, 255);
}
