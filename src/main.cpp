/*
 * ATIVIDADE VIVENCIAL M2 – TRIÂNGULOS COM O MOUSE
 * =============================================================
 * Versão modificada do Exercício 3:
 *
 *  Exercício 3 original:
 *   - Triangle armazenava posição + cor
 *   - Um único VAO, triângulo padrão reposicionado via model matrix
 *   - Clique → cria 1 triângulo na posição do mouse
 *
 *  Esta versão (Atividade Vivencial):
 *   - Triangle armazena vértices (geometria) + cor
 *   - Um único VAO/VBO compartilhado, reconstruído a cada triângulo
 *   - Clique → acumula 1 vértice; a cada 3 cria 1 triângulo
 *   - Cor sorteada para cada novo triângulo (mesmo rand()/RAND_MAX do Ex.3)
 *
 * Projeção paralela ortográfica via GLM:
 *   glm::ortho(0, WIDTH, 0, HEIGHT)  →  1 unidade = 1 pixel
 *
 * Controles:
 *  - CLIQUE ESQUERDO  → adicionar vértice
 *  - ESC              → fechar
 * =============================================================
 */

#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

const GLint WIDTH = 800, HEIGHT = 600;

// ──────────────────────────────────────────────
//  Estrutura de triângulo  (adaptada do Ex.3)
//  Antes: position (vec2) + color (vec3)
//  Agora:  vertices[3] (geometria) + color (vec3)
// ──────────────────────────────────────────────
struct Triangle {
    glm::vec2 vertices[3];
    glm::vec3 color;
};

std::vector<Triangle>  triangles;
std::vector<glm::vec2> currentVertices;   // vértices pendentes (antes de fechar o triângulo)

// ── Um único VAO/VBO para todos os triângulos (mesmo conceito do Ex.3) ──
GLuint VAO, VBO;
// ── VAO/VBO separado apenas para os pontos de feedback ──
GLuint dotVAO, dotVBO;

// ──────────────────────────────────────────────
//  Cor aleatória (mesmo método do Ex.3)
// ──────────────────────────────────────────────
float randomColor() {
    return (float)rand() / (float)RAND_MAX;
}

// ──────────────────────────────────────────────
//  Reconstrói o VBO com todos os vértices de todos os triângulos
// ──────────────────────────────────────────────
void updateBuffer() {
    std::vector<glm::vec2> allVertices;
    for (auto& t : triangles) {
        allVertices.push_back(t.vertices[0]);
        allVertices.push_back(t.vertices[1]);
        allVertices.push_back(t.vertices[2]);
    }
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER,
                 allVertices.size() * sizeof(glm::vec2),
                 allVertices.data(), GL_STATIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

// ──────────────────────────────────────────────
//  Callback de clique do mouse  (GLFW Input Guide – mouse button events)
// ──────────────────────────────────────────────
void mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        double mx, my;
        glfwGetCursorPos(window, &mx, &my);

        // Flip Y: GLFW tem y=0 no topo; ortho tem y=0 embaixo
        currentVertices.push_back(glm::vec2((float)mx, HEIGHT - (float)my));

        // ── A cada 3 vértices: cria um triângulo ──
        if (currentVertices.size() == 3) {
            Triangle t;
            t.vertices[0] = currentVertices[0];
            t.vertices[1] = currentVertices[1];
            t.vertices[2] = currentVertices[2];
            t.color = glm::vec3(randomColor(), randomColor(), randomColor());

            triangles.push_back(t);
            currentVertices.clear();

            updateBuffer();

            printf("[TRIANGULO %d] cor (%.2f, %.2f, %.2f)\n",
                   (int)triangles.size(), t.color.r, t.color.g, t.color.b);
        }

        // Atualiza pontos de feedback (vértices ainda pendentes)
        glBindBuffer(GL_ARRAY_BUFFER, dotVBO);
        glBufferData(GL_ARRAY_BUFFER,
                     currentVertices.size() * sizeof(glm::vec2),
                     currentVertices.data(), GL_DYNAMIC_DRAW);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
    }
}

int main() {
    srand((unsigned int)time(NULL));

    if (!glfwInit()) return EXIT_FAILURE;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "Atividade Vivencial M2 | Triangulos", nullptr, nullptr);
    if (!window) { glfwTerminate(); return EXIT_FAILURE; }

    glfwMakeContextCurrent(window);
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) return EXIT_FAILURE;

    glfwSetMouseButtonCallback(window, mouse_button_callback);

    // ── Shaders ──
    const char* vertex_shader =
        "#version 410\n"
        "layout (location = 0) in vec2 vPosition;"
        "uniform mat4 projection;"
        "void main() {"
        "   gl_Position = projection * vec4(vPosition, 0.0, 1.0);"
        "   gl_PointSize = 10.0;"
        "}";

    const char* fragment_shader =
        "#version 410\n"
        "uniform vec3 triangleColor;"
        "out vec4 frag_color;"
        "void main() {"
        "   frag_color = vec4(triangleColor, 1.0);"
        "}";

    int vs = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vs, 1, &vertex_shader, NULL);
    glCompileShader(vs);

    int fs = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fs, 1, &fragment_shader, NULL);
    glCompileShader(fs);

    int shader_programme = glCreateProgram();
    glAttachShader(shader_programme, vs);
    glAttachShader(shader_programme, fs);
    glLinkProgram(shader_programme);
    glDeleteShader(vs);
    glDeleteShader(fs);

    // ── VAO/VBO principal (todos os triângulos) ──
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, 0, nullptr, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(glm::vec2), (GLvoid*)0);
    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // ── VAO/VBO para pontos de feedback (vértices pendentes) ──
    glGenVertexArrays(1, &dotVAO);
    glGenBuffers(1, &dotVBO);
    glBindVertexArray(dotVAO);
    glBindBuffer(GL_ARRAY_BUFFER, dotVBO);
    glBufferData(GL_ARRAY_BUFFER, 0, nullptr, GL_DYNAMIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(glm::vec2), (GLvoid*)0);
    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // ── Projeção ortográfica: 1 unidade = 1 pixel ──
    glm::mat4 projection = glm::ortho(0.0f, (float)WIDTH, 0.0f, (float)HEIGHT);

    glEnable(GL_PROGRAM_POINT_SIZE);

    printf("\n========================================\n");
    printf("  ATIVIDADE VIVENCIAL M2\n");
    printf("========================================\n");
    printf("  CLIQUE ESQUERDO  -> adicionar vertice\n");
    printf("  A cada 3 cliques -> triangulo novo\n");
    printf("  ESC              -> fechar\n");
    printf("========================================\n\n");

    // ──────────────────────────────────────────
    //  Loop principal
    // ──────────────────────────────────────────
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, GLFW_TRUE);

        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shader_programme);
        glUniformMatrix4fv(glGetUniformLocation(shader_programme, "projection"),
                           1, GL_FALSE, glm::value_ptr(projection));

        // ── Desenha triângulos completos ──
        glBindVertexArray(VAO);
        for (int i = 0; i < (int)triangles.size(); i++) {
            glUniform3fv(glGetUniformLocation(shader_programme, "triangleColor"),
                         1, glm::value_ptr(triangles[i].color));
            glDrawArrays(GL_TRIANGLES, i * 3, 3);
        }

        // ── Desenha vértices pendentes como pontos brancos ──
        if (!currentVertices.empty()) {
            glUniform3f(glGetUniformLocation(shader_programme, "triangleColor"),
                        1.0f, 1.0f, 1.0f);
            glBindVertexArray(dotVAO);
            glDrawArrays(GL_POINTS, 0, (GLsizei)currentVertices.size());
        }

        glBindVertexArray(0);
        glfwSwapBuffers(window);
    }

    glfwTerminate();
    return EXIT_SUCCESS;
}
