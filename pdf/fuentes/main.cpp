#include <iostream>

#include "display.h"
#include "paths.h"

int main() {
  std::cout << "PDF Avion - Fondo: " << pdf::paths::kBackgroundImage
            << std::endl;

  if (!pdf::display::RunBackground(pdf::paths::kBackgroundImage)) {
    std::cerr << "No se pudo mostrar el fondo." << std::endl;
    return 1;
  }

  return 0;
}
