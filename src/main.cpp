#include "ui/main_window.h"

/**
 * @brief Start the delivery management application.
 * @return Program exit code.
 */
int main() {
    delivery::MainWindow window;
    window.show();
    return Fl::run();
}
