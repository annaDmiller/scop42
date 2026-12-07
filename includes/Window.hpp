#ifndef SCOP_WINDOW_HPP
# define SCOP_WINDOW_HPP

# include <glad/gl.h>
# include <GLFW/glfw3.h>
# include <string>

const int HEIGHT = 800;
const int WIDTH = 1000;

class Window
{
    private:
        GLFWwindow* _window = nullptr;
        int _width = WIDTH;
        int _height = HEIGHT;

        bool _glfwInit = false;
        std::string _err;

        static void framebufferSizeCallback(GLFWwindow* window, int width, int height);
        static void mouseCallback(GLFWwindow* window, double xPos, double yPos);

    public:
        Window() = default;
        ~Window();
        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;
        
        bool create(const int width, const int height, const std::string& title);

        bool shouldClose() const;
        void requestClose();
        void close();

        void pollEvents() const;
        void swapBuffers() const;

        void clear(float r,float g,float b,float a);

        GLFWwindow* getWindow() const;
        int getWidth() const;
        int getHeight() const;
        float getAspectRatio() const;
        const std::string getError() const;
};

#endif