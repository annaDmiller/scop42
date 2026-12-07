#include <scop.hpp>

int main(int argc, char** argv)
{
    if (argc != 2)
    {
        std::cout << "ERROR: the launch usage - ./scop <path_to_obj_file>. Please, try again." << std::endl;
        return 1;
    }

    if (!validateOBJFile(argv[1]))
        return 1;
    
    t_all all;
    all.prog = NULL;
    all.window = NULL;
    all.texture = NULL;
    all.objModel = NULL;

    all.objModel = new Model();
    if (!all.objModel)
    {
        std::cerr << "ERROR: impossible to create Model instance. Please, try again later." << std::endl;
        return 1;
    }

    if (!all.objModel->load(std::string(argv[1])))
    {
        std::cerr << all.objModel->getError() << std::endl;
        delete all.objModel;
        return 1;
    }

    all.window = new Window();
    if (!all.window)
    {
        std::cerr << "ERROR: impossible to initialize the window." << std::endl;
        delete all.objModel;
        return 1;
    }

    if (!all.window->create(WIDTH, HEIGHT, all.objModel->getObjName()))
    {
        std::cerr << "ERROR: WINDOW: " << all.window->getError() << std::endl;
        delete all.objModel;
        delete all.window;
        return 1;
    }

    bool suc = false;
    all.prog = new Shader(VERTEX_SHADER, FRAGMENT_SHADER, suc);
    if (!all.prog || !suc)
    {
        std::cerr << "ERROR: impossible to create Shader program." << std::endl;
        delete all.objModel;
        delete all.window;
        return 1;
    }
    all.prog->use();

    if (!all.objModel->uploadToGPU())
    {
        std::cerr << all.objModel->getError() << std::endl;
        delete all.objModel;
        delete all.prog;
        delete all.window;
        return 1;
    }

    all.texture = new Texture();
    if (!all.texture)
    {
        std::cerr << "ERROR: impossible to allocate memory for Texture." << std::endl;
        delete all.objModel;
        delete all.prog;
        delete all.window;
        return 1;
    }

    if (!all.texture->load("textures/kitten.ppm"))
    {
        std::cerr << all.texture->getError() << std::endl;
        delete all.texture;
        delete all.objModel;
        delete all.prog;
        delete all.window;
        return 1;
    }

    initRenderingSettings();
    runProgram(all);
    clearAll(all);

    return 0;
}

void runProgram(t_all& allStruct)
{
    double lastFrameTime = glfwGetTime();

    while (!allStruct.window->shouldClose())
    {
        double currentFrameTime = glfwGetTime();
        float deltaTime = static_cast<float>(currentFrameTime - lastFrameTime);
        lastFrameTime = currentFrameTime;

        allStruct.window->pollEvents();
        processInput(allStruct.window);

        // TODO: model rotation
        // TODO: model translation
        // TODO: texture transition

        if (allStruct.window->getWidth() == 0
            || allStruct.window->getHeight() == 0)
        {
            glfwWaitEvents();
            lastFrameTime = glfwGetTime();
            continue ;
        }

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        // TODO: activate shader program

        // TODO: update uniforms - matrixes, lightning, texture

        // allStruct.texture->bind(0);
        // allStruct.objModel->draw();

        allStruct.window->swapBuffers();
    }
}

void clearAll(t_all& allStruct)
{

}