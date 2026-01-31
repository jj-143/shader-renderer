#define STB_IMAGE_IMPLEMENTATION
#include <stb/stb_image.h>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb/stb_write.h>

void setupSTB() {
  stbi_set_flip_vertically_on_load(true);
  stbi_flip_vertically_on_write(true);
}
