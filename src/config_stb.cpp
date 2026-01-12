#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb/stb_write.h>

void setupSTB() {
  stbi_flip_vertically_on_write(true);
  //
}
