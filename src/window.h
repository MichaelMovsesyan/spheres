#pragma once

// Opens the window when created and closes it when destroyed. Create it before
// anything that uses the graphics card, so that it's destroyed last.
class Window {
 public:
  Window(int width, int height, const char* title);
  ~Window();

  Window(const Window&) = delete;
  Window& operator=(const Window&) = delete;
};
