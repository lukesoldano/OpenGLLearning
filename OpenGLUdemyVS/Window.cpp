#include "Window.hpp"

#include <iostream>
#include <stdio.h>

Window::Window()
{
    for (auto i = 0; i < sizeof(m_keys) / sizeof(bool); ++i)
        m_keys[i] = false;
}

Window::Window(std::string&& window_name, GLint width_px, GLint height_px) :
    m_window_name(std::move(window_name)),
	m_width_px(width_px),
	m_height_px(height_px)
{
    for (auto i = 0; i < sizeof(m_keys) / sizeof(bool); ++i)
        m_keys[i] = false;
}

Window::~Window()
{
    if (!m_window)
        glfwDestroyWindow(m_window);

    glfwTerminate();
}

int Window::initialize()
{
    if (glfwInit() != GLFW_TRUE)
    {
        std::cout << "GLFW init failed!" << std::endl;
        return 1;
    }

    glfwSetErrorCallback([](int err_code, const char* err_str)
        {
            std::cout << "GLFW ERR: " << err_code << " - " << err_str << std::endl;
        }
    );

    // Setup GLFW win props
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE); // Use no deprecated features
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE); // Allow forward compatability

    m_window = glfwCreateWindow(m_width_px, m_height_px, m_window_name.c_str(), nullptr, nullptr);
    if (!m_window)
    {
        std::cout << "GLFW window creation failed!" << std::endl;
        return 1;
    }

    // Set up input handling
    glfwSetWindowUserPointer(m_window, this);
    create_callbacks();
    glfwSetInputMode(m_window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    // Get buffer size information
    int buffer_width = 0;
    int buffer_height = 0;
    glfwGetFramebufferSize(m_window, &buffer_width, &buffer_height);

    // Set context for GLEW to use
    glfwMakeContextCurrent(m_window);

    // Allow modern extension features
    glewExperimental = GL_TRUE;

    if (glewInit() != GLEW_OK)
    {
        std::cout << "GLEW init failed!" << std::endl;
        return 1;
    }

    // Enable depth buffer (p1)
    glEnable(GL_DEPTH_TEST);

    // Setup viewport size
    glViewport(0, 0, buffer_width, buffer_height);

    return 0;
}

GLdouble Window::get_cursor_x_change()
{
    GLdouble change = m_xy_positions[2];
    m_xy_positions[2] = 0.0f;
    return change;
}

GLdouble Window::get_cursor_y_change()
{
    GLdouble change = m_xy_positions[3];
    m_xy_positions[3] = 0.0f;
    return change;
}

void Window::create_callbacks()
{
    glfwSetKeyCallback(m_window, handle_keys);
    glfwSetCursorPosCallback(m_window, handle_mouse);
}

void Window::handle_keys(GLFWwindow* window, int key, int code, int action, int mode)
{
    if (!window)
    {
        std::cout << "handle_keys() received null window!" << std::endl;
        return;
    }

    auto window_owner = static_cast<Window*>(glfwGetWindowUserPointer(window));
    if (!window_owner)
    {
        std::cout << "handle_keys() could not cast window to Window class!" << std::endl;
        return;
    }

    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, GL_TRUE);

    if (key >= 0 && key <= NUM_USER_KEYS)
    {
        if (action == GLFW_PRESS)
            window_owner->m_keys[key] = true;
        else if (action == GLFW_RELEASE)
            window_owner->m_keys[key] = false;
    }
}

void Window::handle_mouse(GLFWwindow* window, double x_position, double y_position)
{
    if (!window)
    {
        std::cout << "handle_mouse() received null window!" << std::endl;
        return;
    }

    auto window_owner = static_cast<Window*>(glfwGetWindowUserPointer(window));
    if (!window_owner)
    {
        std::cout << "handle_mouse() could not cast window to Window class!" << std::endl;
        return;
    }

    if (window_owner->m_mouse_first_moved)
    {
        window_owner->m_xy_positions[0] = x_position;
        window_owner->m_xy_positions[1] = y_position;
        window_owner->m_mouse_first_moved = false;
    }

    window_owner->m_xy_positions[2] = x_position - window_owner->m_xy_positions[0];
    window_owner->m_xy_positions[3] = window_owner->m_xy_positions[1] - y_position;

    window_owner->m_xy_positions[0] = x_position;
    window_owner->m_xy_positions[1] = y_position;
}