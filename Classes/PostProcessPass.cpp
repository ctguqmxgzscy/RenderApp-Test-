#include "PostProcessPass.h"
#include "Shader.h"

PostProcessPass::PostProcessPass(GLuint outputFbo, GLuint fullscreenVao)
    : outputFbo_(outputFbo), fullscreenVao_(fullscreenVao) {}

void PostProcessPass::Execute(GLuint inputTexture, Shader& shader) const
{
    glBindFramebuffer(GL_FRAMEBUFFER, outputFbo_);
    glDisable(GL_DEPTH_TEST);
    glClearColor(0.5f, 0.5f, 0.5f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    shader.use();
    glBindVertexArray(fullscreenVao_);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, inputTexture);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}
