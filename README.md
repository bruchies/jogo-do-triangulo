# Atividade Vivencial M2 – Triângulos com o Mouse

Aplicação OpenGL que permite desenhar triângulos na tela clicando com o mouse. Cada clique adiciona um vértice e, a cada 3 vértices, um triângulo é formado com uma cor aleatória.

## Descrição

Versão modificada do Exercício 3 do Módulo 2, com as seguintes adaptações:

- Cada clique cria **1 vértice** (em vez de um triângulo completo)
- A cada **3 vértices**, um triângulo é formado automaticamente
- Cada triângulo recebe uma **cor sorteada aleatoriamente**
- Projeção paralela ortográfica (1 unidade = 1 pixel, janela 800×600)
- Vértices pendentes são exibidos como pontos brancos enquanto o triângulo não está completo

## Controles

| Ação | Tecla |
|------|-------|
| Adicionar vértice | Clique esquerdo |
| Fechar | ESC |

## Dependências

- OpenGL
- [GLFW](https://www.glfw.org/)
- [GLEW](http://glew.sourceforge.net/)
- [GLM](https://github.com/g-truc/glm)

### Instalação das dependências (macOS)

```bash
brew install glfw glew glm
```

## Como compilar e executar

```bash
cmake -S . -B build
cmake --build build
./build/triangulos
```
