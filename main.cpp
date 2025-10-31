#include "camera.h"
#include "color.h"
#include "hittable.h"
#include "hittable_list.h"
#include "math.h"
#include "sphere.h"
#include "vec.h"

template <std::floating_point T> color ray_color(const ray &r, const hittable<T> &world) {
  hit_record<T> rec;
  if (world.hit(r, interval(0.0, infinity<T>), rec))
    return 0.5 * (rec.normal + color(1.0));
  auto a = 0.5 * (r.direction().y() + 1.0);
  return mix(color(1.0), color(0.5, 0.7, 1.0), a);
}

int main() {
  // Image
  auto aspect_ratio = 16.0 / 9.0;
  int image_width = 400;
  int image_height = std::max(1, int(image_width / aspect_ratio));
  std::string filename = "../images/image1.ppm";
  std::ofstream imagefs(filename);
  imagefs << "P3\n" << image_width << " " << image_height << "\n255\n";

  int samples_per_pixel = 100; // Count of randoms samples per pixel
  double pixel_samples_scale = 1.0 / samples_per_pixel;

  // World
  hittable_list<double> world;
  world.add(std::make_shared<sphere<double>>(point3(0.0, 0.0, -1), 0.5));
  world.add(std::make_shared<sphere<double>>(point3(0.0, -100.5, -1), 100.0));

  // Camera
  camera cam(double(image_width) / image_height, radians(90.0));

  // Render
  for (int y = 0; y < image_height; y++) {
    std::clog << "\rScanlines remaining: " << (image_height - y) << " " << std::flush;
    for (int x = 0; x < image_width; x++) {
      // Anti-aliasing - sample multiple random rays around the pixel
      color pixel_color(0.0);
      for (int sample = 0; sample < samples_per_pixel; sample++) {
        auto offset = sample_square<double>();
        auto pixel_center_x = double(offset.x() + x + 0.5) / (image_width - 1);
        auto pixel_center_y = double(offset.y() + y + 0.5) / (image_height - 1);

        ray r = cam.getRay(pixel_center_x, pixel_center_y);
        pixel_color += ray_color(r, world);
      }
      write_color(imagefs, pixel_samples_scale * pixel_color);
    }
  }
  std::clog << "\rDone.                 \n";

  // Write image file
  imagefs.close();

  return 0;
}