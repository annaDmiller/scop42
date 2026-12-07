#include "Window.hpp"

Window::~Window()
{
    close();
}

void Window::close()
{
    if (_window)
    {
        glfwDestroyWindow(_window);
        _window = nullptr;
    }

    if (_glfwInit)
    {
        glfwTerminate();
        _glfwInit = false;
    }

    _width = 0;
    _height = 0;
}

bool Window::create(const int width, const int height, const std::string& title)
{
    if (_window != nullptr)
    {
        _err = "Window is already initialized";
        return false;
    }

    _err.clear();

    if (width <= 0 || height <= 0)
    {
        _err = "Invalid window dimensions";
        return false;
    }

    if(glfwInit() != GLFW_TRUE)
    {
        _err = "GLFW initialization failed.";
        return false;
    }
    
    _glfwInit = true;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_SAMPLES, 4);
    glfwWindowHint(GLFW_DEPTH_BITS, 24);

    _window = glfwCreateWindow(width, height, title.c_str(), NULL, NULL);
    if(!_window)
    {
        _err = "Could not create GLFW window.";
        close();
        return false;
    }
    
    glfwMakeContextCurrent(_window);
    glfwSwapInterval(1);
    glfwGetFramebufferSize(_window, &_width, &_height);
    glfwSetWindowUserPointer(_window, this);
    glfwSetFramebufferSizeCallback(_window, framebufferSizeCallback);
    glfwSetCursorPosCallback(_window, mouseCallback);
    glfwSetInputMode(_window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    
    glViewport(0, 0, _width, _height);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    return true;
}

void Window::framebufferSizeCallback(GLFWwindow* window, int width, int height)
{
    Window* self = static_cast<Window*>(glfwGetWindowUserPointer(window));
    if(self)
    {
        self->_width = width;
        self->_height = height;
    }
    glViewport(0, 0, width, height);
}

void Window::mouseCallback(GLFWwindow* window, double xPos, double yPos)
{

}

bool Window::shouldClose() const
{
    return !_window || glfwWindowShouldClose(_window);
}

void Window::requestClose()
{
    if (_window)
        glfwSetWindowShouldClose(_window, GLFW_TRUE);
}

void Window::pollEvents() const
{
    glfwPollEvents();
}

void Window::swapBuffers() const
{
    if(_window)
        glfwSwapBuffers(_window);
}

void Window::clear(float r, float g, float b, float a)
{
    glClearColor(r, g, b, a);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

GLFWwindow* Window::getWindow() const
{
    return _window;
}

int Window::getWidth() const
{ 
    return _width;
}

int Window::getHeight() const
{
    return _height;
}

float Window::getAspectRatio() const
{
    if (_height == 0)
        return 1.0f;

    return static_cast<float>(_width) / static_cast<float>(_height);
}

const std::string Window::getError() const
{
    return _err;
}