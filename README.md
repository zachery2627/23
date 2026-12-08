[README (12)(1).md](https://github.com/user-attachments/files/36049641/README.12.1.md)
[![Open in GitHub Codespaces](https://github.com/codespaces/badge.svg)](https://codespaces.new/jdtournier/cpp_assignment2_image_metrics/tree/solution?quickstart=1)


# BEng Biomedical Engineering
### Object-Oriented Programming (5CCYB041) &ndash; Assessment 2


## Objective

To demonstrate proficiency in C++ by developing a program to perform a defined computational task.


# Assessment criteria

Your submission will be marked according to the following criteria:

**40%: Performance**
- Does the program compile?
- Does the program run successfully?
- Is the output correct?
- Does the program meet all requirements?
- Is the code for each individual aspect of the task correct?
- Are command-line arguments handled correctly?

**30%: Design**
- Is the code logically organised?
- Does it use appropriate C++ features?
- Does it make good use of control and data structures?
- Does it make good use of functions?
- Does it make good use of classes?
- Does the code include error checking and appropriate handling?
- Does it make good use of more advanced C++ features such as template programming or operator overloading, where appropriate?

**30%: Maintainability**
- Is the code easily understandable?
- Is the code designed for modularity and re-use?
- Is the code organised across multiple files?
- Are classes, functions and variables given interpretable names?
- Does the code follow established naming conventions?
- Does the code include comments where appropriate?
- Is code indentation correct throughout?




---

# Introduction

In quantitative digital pathology, bioengineers analyse images of cells to measure protein expression. A standard digital micrograph is represented as a Grayscale Image, a 2D matrix of pixels where each value represents light intensity (from 0 = pure black to 255 = pure white).

To analyse specific cells without interference from background noise, engineers perform Image Segmentation. This involves thresholding the image to create a Binary Mask. By mathematically combining the original grayscale image with the binary mask, we can isolate the regions of interest (the cells) and calculate clinical metrics.

To analyse specific cells without interference from background noise, engineers perform Image Segmentation. This involves thresholding the image to create a Binary Mask. By mathematically combining the original grayscale image with the binary mask, we can isolate the regions of interest (the cells) and calculate clinical metrics.

![image thresholding](image.png)
*Applying a binary mask to segment a grayscale medical image.*

# Instructions

Your task in this assignment is to write a C++ program to read a grayscale image from a file, compute and apply a threshold to generate a binary mask, compute the metrics on the segmented image, and write a formatted analysis report to an output file.

Your program should perform the following main steps:
1. Load the image data from a text file specified as a command-line argument.
2. Compute the histogram of the image 
3. Compute the threshold using the *histogram valley* method: find the two main peaks on the histogram and choose the lowest point between them. 
4. Use the threshold to generate the binary mask 
5. Apply the binary mask to the original image and isolate the cells.
6. Extract features from the segmented image: 
7. Write a summary report of the analysis to an output text file (specified as a command-line argument).

# Program requirements

> [!IMPORTANT]
> It is not sufficient for your submission simply to address the requirements outlined below: you will be assessed primarily on the *quality* of the code produced.
>
> Extra credit will be given to solutions that make judicious and appropriate use of advanced C++ features to avoid code duplication, promote code re-use, enhance readability, reduce the maintenance burden, and improve the usability of the program from the user's perspective. This includes notably: error handling and reporting, functions and classes, operator overloading and template programming.

## Command-line interface 

Your program should accept at least 2 arguments: the filename containing the image and the filename to use for the output report.

## Loading the input data 

You are provided with two data files (`image1.txt`, `image2.txt`) containing synthetic images. The data in each file is formatted as illustrated below:
```
100 150
100 101 109 102 …
101 101 102 111 …
…
```

In more detail:
- The first line contains the two numbers representing the image’s width and height.
- Subsequent lines contain the pixel values separated by whitespace, and arranged row-by-row.
- Your program should be capable of loading any file provided in this format, regardless of the number of data rows.

## Compute the image histogram 

The histogram $h$ of an image represents the distribution of pixel intensities. 

For an 8-bit grayscale image, intensity values range from 0 to 255 and for each intensity level $i$ in [0-255], $h(i)$ = number of pixels with intensity $i$.

## Compute the threshold and the binary mask

Your program should 
- Identify the two highest peaks in the histogram
  - this is defined as a value with a count larger than any of the counts within its 10 nearest neighbouring values (in other words, the value at $n$ is a peak if its count is larger than the counts for any value between $n-10$ to $n+10$).
- Find the valley between the two peaks, i.e., the minimum value.
- Using the computed threshold T, generate a binary mask of the image.

For each pixel $I(i,j)$ in the input image, compute the corresponding output pixel $M(i,j)$ as follows:

$$ M(i,j) = \begin{cases} 
0 & \mbox{if } I(i,j) \leq T \\ 
1 & \mbox{if } I(i,j) > T 
\end{cases} $$

## Segment the image 

Compute the segmented image as $S = I \times M$, where $\times$ represents pixel-wise multiplication:

$$ S(i,j) = I(i,j) \times M(i,j) $$

or equivalently:

$$ S(i,j) = \begin{cases} 
I(i,j) & \mbox{if } M(i,j) = 1 \\
0 & \mbox{if } M(i,j) = 0
\end{cases} $$

## Compute the metrics

Compute the following metrics: 

### The Total Cell Area A:

$$ A = \sum_{i,j} M(i,j) $$

### The Mean Intensity

$$ \mu = \frac{1}{A} \sum_{i,j \in M} S(i,j) $$

Where $i,j \in M$ refers to positions $(i,j)$ where $M(i,j) = 1$.
 
### The variance

$$ \sigma^2 = \frac{1}{A}  \sum_{i,j \in M} \left( S(i,j) - \mu \right)^2 $$
 

## Writing the result to file

Your program should write its final report to the text file specified as the second command-line argument. This should include:
- The value of  the computed threshold.
- The Total Cell Area, computed as the number of pixels of the segmented cell .
- The Mean Intensity and the variance of the segmented cell.

An example report is shown below:
```
Optimal Threshold Calculated: 114
Total Cell Area: 450 pixels 
Mean Intensity: 184.2 
Variance: 45.6
```
Your program should save both the binary mask and the segmented image to text files.

Assuming `filename.txt` is the name of the input image file, then the segmented image should be saved as: `filename_seg.txt`, and the binary mask should be saved as `filename_mask.txt`. The output format should follow the same format as the input image.

