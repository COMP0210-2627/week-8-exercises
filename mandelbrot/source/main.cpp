#include <math.h>
#include <cmath>
#include <chrono>
#include <iostream>
#include <complex>
#include "ImageUtils.h"

typedef std::chrono::high_resolution_clock timingClock;

double t_seconds(std::chrono::time_point<timingClock> t1, std::chrono::time_point<timingClock> t2)
{
    return (t2 - t1).count() / 1e9;
}

int main(int argc, char** argv) 
{
  if(argc != 5)
  {
    std::cout << "Mandelbrot plotter must be provided with appropriate limits in x and y dimensions.\n"
              << "./mandelbrot <xmin> <xmax> <ymin> <ymax>" << std::endl;
    return -1;
  }

  const int NPOINTS = 1024;
  const int MAXITER = 1024;

  double x_min = std::stod(argv[1]);
  double x_max = std::stod(argv[2]);
  double y_min = std::stod(argv[3]);
  double y_max = std::stod(argv[4]);

  Image mandelbrotImage(NPOINTS, NPOINTS);

  double dx = (x_max - x_min)/NPOINTS;
  double dy = (y_max - y_min)/NPOINTS;

  std::complex<double> z, c;
  int n_outside = 0;

  auto start = timingClock::now();

  // Iterate over entire domain
  for(int i=0; i<NPOINTS; ++i) 
  {
    for(int j=0; j<NPOINTS; ++j) 
    {
      // Set c to point inside domain
      c.real(x_min + i*dx);
      c.imag(y_min + j*dy);

      // Initial condition for z is c
      z = c;
      int iter;
      for (iter=0; iter<MAXITER; iter++)
      {
        // Iterate z = z^2 + c
        z = z*z + c;

        // If |z| > 2, point is outside Mandelbrot set
        if (std::abs(z) > 2.0e0) 
        {
          n_outside++; 
          break;
        }
      }
      mandelbrotImage(i, j) = mandelbrotColour(iter, MAXITER);
    }
  }

  auto stop = timingClock::now();
  double duration = t_seconds(start, stop);

  double area = static_cast<double>(NPOINTS*NPOINTS-n_outside) / static_cast<double>(NPOINTS*NPOINTS) * (x_max - x_min)*(y_max-y_min);
  std::cout << "Area of Mandelbrot set within bounds: " << area << std::endl;

  mandelbrotImage.Save("MandelbrotSet.pbm");
  std::cout << "Time = " << duration << " s" << std::endl;
}
