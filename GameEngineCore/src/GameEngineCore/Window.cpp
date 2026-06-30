#include <GameEngineCore/Window.hpp>
#include <GameEngineCore/Log.hpp>
// #include <GameEngineCore/Rendering/OpenGL/ShaderProgram.hpp>
// #include <GameEngineCore/Rendering/OpenGL/VertexBuffer.hpp>
// #include <GameEngineCore/Rendering/OpenGL/IndexBuffer.hpp>
// #include <GameEngineCore/Rendering/OpenGL/VertexArray.hpp>
// #include <GameEngineCore/Camera.hpp>
#include <GameEngineCore/Modules/UIModule.hpp>

#include <GameEngineCore/Rendering/OpenGL/Renderer_OpenGL.hpp>

// #include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <imgui/imgui.h>
#include <imgui/backends/imgui_impl_opengl3.h>
#include <imgui/backends/imgui_impl_glfw.h>

// #include <glm/mat3x3.hpp>
// #include <glm/trigonometric.hpp>

namespace GameEngine{

    // static bool s_GLFW_initialized = false;
    // GLfloat points[] = {
    //     0.0f, 0.5f, 0.0f,
    //     0.5f, -0.5f, 0.0f,
    //     -0.5f, -0.5f, 0.0f
    // };
    // GLfloat colors[] = {
    //     1.0f, 0.0f, 0.0f,
    //     0.0f, 1.0f, 0.0f,
    //     0.0f, 0.0f, 1.0f
    // };
    // GLfloat positions_colors[] = {
    //     -0.5f, -0.5f, 0.0f,  1.0f, 1.0f, 0.0f,
    //      0.5f, -0.5f, 0.0f,  0.0f, 1.0f, 1.0f,
    //     -0.5f,  0.5f, 0.0f,  1.0f, 0.0f, 1.0f,
    //      0.5f,  0.5f, 0.0f,  1.0f, 0.0f, 0.0f,
    //     -0.5f,  0.5f, 0.0f,  1.0f, 0.0f, 1.0f,
    //      0.5f, -0.5f, 0.0f,  0.0f, 1.0f, 1.0f  
    // };
    // GLfloat positions_colors2[] = {
    //     -0.5f, -0.5f, 0.0f,   1.0f, 1.0f, 0.0f,
    //      0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 1.0f,
    //     -0.5f,  0.5f, 0.0f,   1.0f, 0.0f, 1.0f,
    //      0.5f,  0.5f, 0.0f,   1.0f, 0.0f, 0.0f 
    // };
    // GLint indices[] = {
    //     0, 1, 2, 3, 2, 1
    // };
    // const char* vertex_shader = 
    // R"(
    //     #version 460
    //     layout(location = 0) in vec3 vertex_position;
    //     layout(location = 1) in vec3 vertex_color;
    //     uniform mat4 model_matrix;
    //     uniform mat4 view_projection_matrix;
    //     out vec3 color;
    //     void main() 
    //     {
    //         color = vertex_color;
    //         gl_Position = view_projection_matrix * model_matrix * vec4(vertex_position, 1.0);
    //     }
    // )";
    // const char* fragment_shader = 
    // R"(
    //     #version 460
    //     in vec3 color;
    //     out vec4 frag_color;
    //     void main() 
    //     {
    //         frag_color = vec4(color, 1.0);
    //     }
    // )";
    // //GLuint shader_program;
    // std::unique_ptr<ShaderProgram> p_shader_program;
    // // std::unique_ptr<VertexBuffer> p_points_vbo;
    // // std::unique_ptr<VertexBuffer> p_colors_vbo;
    // // std::unique_ptr<VertexArray> p_vao_2buffers;
    // std::unique_ptr<VertexBuffer> p_positions_colors_vbo;
    // std::unique_ptr<IndexBuffer> p_index_buffer;
    // std::unique_ptr<VertexArray> p_vao;
    // float scale[3] = {1.f, 1.f, 1.f};
    // float rotate = 0.f;
    // float translate[3] = {0.f, 0.f, 0.f};
    // float camera_position[3] = {0.f, 0.f, 1.f};
    // float camera_rotation[3] = {0.f, 0.f, 0.f};
    // bool perspective_camera = false;
    // Camera camera;

    Window::Window(std::string title, const unsigned int width, const unsigned int height)
        : m_data({std::move(title), width, height})
    {
        int resultCode = init();

        // IMGUI_CHECKVERSION();
        // ImGui::CreateContext();
        // ImGui_ImplOpenGL3_Init();
        // ImGui_ImplGlfw_InitForOpenGL(m_pWindow, true);
    }

    Window::~Window()
    {
        shutdown();
    }

    int Window::init()
    {
        LOG_INFO("Creating window {0} size {1}x{2}", m_data.title, m_data.width, m_data.height);

        glfwSetErrorCallback([](int error_code, const char* description)
        {
            LOG_CRIT("GLFW Error: {0}", description);
        });
        
        /* Initialize the library */

        if (!glfwInit())
        {
            LOG_CRIT("Can't initilaze GLFW!");
            return -1;
        }        

        /* Create a windowed mode window and its OpenGL context */
        m_pWindow = glfwCreateWindow(m_data.width, m_data.height, m_data.title.c_str(), nullptr, nullptr);
        if (!m_pWindow)
        {
            LOG_CRIT("Can't create window {0} size {1}x{2}", m_data.title, m_data.width, m_data.height);
            return -2;
        }

        /* Make the window's context current */
        if(!Renderer_OpenGL::init(m_pWindow))
        {
            LOG_CRIT("Failed to initialise OpenGL Renderer");
            return -3;
        }

        // glfwMakeContextCurrent(m_pWindow);
        // if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)){
        //     LOG_CRIT("Failed to initialise GLAD");
        //     return -3;
        // }

        glfwSetWindowUserPointer(m_pWindow, &m_data);

        glfwSetKeyCallback(m_pWindow, 
            [](GLFWwindow* pWindow, int key, int scancode, int action, int mods){
                WindowData& data = *static_cast<WindowData*> (glfwGetWindowUserPointer(pWindow));
                switch (action)
                {
                    case GLFW_PRESS:
                    {
                        // LOG_INFO("Press {0}", (char)key);
                        EventKeyPressed event(static_cast<KeyCode>(key), false);
                        data.eventCallbackFn(event);
                    }    
                    break;
                    case GLFW_RELEASE:
                    {
                        // LOG_INFO("Release {0}", (char)key);
                        EventKeyReleased event(static_cast<KeyCode>(key));
                        data.eventCallbackFn(event);
                    }
                    break;
                    case GLFW_REPEAT:
                    {
                        // LOG_INFO("Repeat {0}", (char)key);
                        EventKeyPressed event(static_cast<KeyCode>(key), true);
                        data.eventCallbackFn(event);
                    }
                    break;
                }    
            }
        );

        glfwSetMouseButtonCallback(m_pWindow, 
            [](GLFWwindow* pWindow, int button, int action, int mods){
                WindowData& data = *static_cast<WindowData*> (glfwGetWindowUserPointer(pWindow));
                double x_pos;
                double y_pos;
                glfwGetCursorPos(pWindow, &x_pos, &y_pos);

                switch (action)
                {
                    case GLFW_PRESS:
                    {
                        // LOG_INFO("Press {0}", (char)key);
                        EventMouseButtonPressed event(static_cast<MouseButton>(button), x_pos, y_pos);
                        data.eventCallbackFn(event);
                    }    
                    break;
                    case GLFW_RELEASE:
                    {
                        // LOG_INFO("Release {0}", (char)key);
                        EventMouseButtonReleased event(static_cast<MouseButton>(button), x_pos, y_pos);
                        data.eventCallbackFn(event);
                    }
                    break;                    
                }    
            }
        );

        glfwSetWindowSizeCallback(m_pWindow,
            [](GLFWwindow* pWindow, int width, int height){
                // LOG_INFO("New size {0}x{1}", width, height);
                WindowData& data = *static_cast<WindowData*> (glfwGetWindowUserPointer(pWindow));
                data.width = width;
                data.height = height;
                EventWindowResize event(width, height);
                data.eventCallbackFn(event);
            }
        );

        glfwSetCursorPosCallback(m_pWindow,
            [](GLFWwindow* pWindow, double x, double y){
                WindowData& data = *static_cast<WindowData*> (glfwGetWindowUserPointer(pWindow));
                EventMouseMoved event(x, y);
                data.eventCallbackFn(event);
            }
        );

        glfwSetWindowCloseCallback(m_pWindow,
            [](GLFWwindow* pWindow){
                WindowData& data = *static_cast<WindowData*> (glfwGetWindowUserPointer(pWindow));
                EventWindowClose event;
                data.eventCallbackFn(event);
            }
        );

        glfwSetFramebufferSizeCallback(m_pWindow,
            [](GLFWwindow* pWindow, int width, int height){
                Renderer_OpenGL::set_viewport(width, height);
                // glViewport(0, 0, width, height);
            }
        );

        UIModule::on_window_create(m_pWindow);

        // p_shader_program = std::make_unique<ShaderProgram>(vertex_shader,fragment_shader);
        // if(!p_shader_program->isCompiled())
        // {
        //     return false;
        // }
        // // GLuint vs = glCreateShader(GL_VERTEX_SHADER);
        // // glShaderSource(vs, 1, &vertex_shader, nullptr);
        // // glCompileShader(vs);
        // // GLuint fs = glCreateShader(GL_FRAGMENT_SHADER);
        // // glShaderSource(fs, 1, &fragment_shader, nullptr);
        // // glCompileShader(fs);
        // // shader_program = glCreateProgram();
        // // glAttachShader(shader_program, vs);
        // // glAttachShader(shader_program, fs);
        // // glLinkProgram(shader_program);
        // // glDeleteShader(vs);
        // // glDeleteShader(fs);
        // // GLuint points_vbo = 0;
        // // glGenBuffers(1, &points_vbo);
        // // glBindBuffer(GL_ARRAY_BUFFER, points_vbo);
        // // glBufferData(GL_ARRAY_BUFFER, sizeof(points), points, GL_STATIC_DRAW);
        // // GLuint colors_vbo = 0;
        // // glGenBuffers(1, &colors_vbo);
        // // glBindBuffer(GL_ARRAY_BUFFER, colors_vbo);
        // // glBufferData(GL_ARRAY_BUFFER, sizeof(colors), colors, GL_STATIC_DRAW);
        // // glGenVertexArrays(1, &vao);
        // // glBindVertexArray(vao);
        // // glEnableVertexAttribArray(0);
        // // // glBindBuffer(GL_ARRAY_BUFFER, points_vbo);
        // // p_points_vbo -> bind();
        // // glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, nullptr);
        // // glEnableVertexAttribArray(1);
        // // // glBindBuffer(GL_ARRAY_BUFFER, colors_vbo);
        // // p_colors_vbo -> bind();
        // // glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 0, nullptr);
        // // BufferLayout buffer_layout_1vec3
        // // {
        // //     ShaderDataType::Float3
        // // };
        // // p_vao_2buffers = std::make_unique<VertexArray> ();
        // // p_points_vbo = std::make_unique<VertexBuffer> (points, sizeof(points), buffer_layout_1vec3);
        // // p_colors_vbo = std::make_unique<VertexBuffer> (colors, sizeof(colors), buffer_layout_1vec3);        
        // // p_vao_2buffers -> add_buffer(*p_points_vbo);
        // // p_vao_2buffers -> add_buffer(*p_colors_vbo);
        // BufferLayout buffer_layout_2vec3
        // {
        //     ShaderDataType::Float3,
        //     ShaderDataType::Float3
        // };
        // p_vao = std::make_unique<VertexArray> ();
        // p_positions_colors_vbo = std::make_unique<VertexBuffer> (positions_colors2, sizeof(positions_colors2), buffer_layout_2vec3);
        // p_index_buffer = std::make_unique<IndexBuffer> (indices, sizeof(indices) / sizeof(GLuint));
        // p_vao -> add_vertex_buffer(*p_positions_colors_vbo);
        // p_vao -> set_index_buffer(*p_index_buffer);
        // // glm::mat3 mat_1(4, 0, 0, 2, 8, 1, 0, 1, 0);
        // // glm::mat3 mat_2(4, 2, 9, 2, 0, 4, 1, 4, 2);
        // // glm::mat3 result_mat = mat_1 * mat_2;
        // // LOG_INFO("");
        // // LOG_INFO("|{0:3} {1:3} {2:3}|",result_mat[0][0], result_mat[1][0], result_mat[2][0]);
        // // LOG_INFO("|{0:3} {1:3} {2:3}|",result_mat[0][1], result_mat[1][1], result_mat[2][1]);
        // // LOG_INFO("|{0:3} {1:3} {2:3}|",result_mat[0][2], result_mat[1][2], result_mat[2][2]);
        // // LOG_INFO("");  

        return 0;        
    }

    void Window::shutdown()
    {
        // if(ImGui::GetCurrentContext())
        // {
        //     ImGui::DestroyContext();
        // }
        UIModule::on_window_close();
        glfwDestroyWindow(m_pWindow);
        glfwTerminate();
    }

    void Window::on_update()
    {
        glfwSwapBuffers(m_pWindow);
        glfwPollEvents();
    }

    glm::vec2 Window::get_current_cursor_position() const
    {
        double x_pos;
        double y_pos;
        glfwGetCursorPos(m_pWindow, &x_pos, &y_pos);
        return {x_pos,y_pos};
    }

}