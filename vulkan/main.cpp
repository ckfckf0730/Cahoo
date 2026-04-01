#include <vulkan/vulkan.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
#include <stdexcept>

//add_executable(VulkanWindow main.cpp)

const int WIDTH = 800;
const int HEIGHT = 600;

GLFWwindow* window;
VkDevice device;
VkSwapchainKHR swapchain;
VkSemaphore imageAvailable, renderFinished;
VkCommandBuffer cmd;
VkRenderPass renderPass;
std::vector<VkFramebuffer> framebuffers;
VkQueue graphicsQueue;


extern "C" int CleanBuffer(float r, float g, float b) 
{

    if (!glfwWindowShouldClose(window)) 
    {
        glfwPollEvents();

        uint32_t imageIndex;
        vkAcquireNextImageKHR(device, swapchain, UINT64_MAX, imageAvailable, VK_NULL_HANDLE, &imageIndex);

        vkResetCommandBuffer(cmd, 0);

        VkCommandBufferBeginInfo beginInfo{};
        beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        vkBeginCommandBuffer(cmd, &beginInfo);

        VkClearValue clearColor = { {{r, g, b, 1.0f}} };

        VkRenderPassBeginInfo rpBegin{};
        rpBegin.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
        rpBegin.renderPass = renderPass;
        rpBegin.framebuffer = framebuffers[imageIndex];
        rpBegin.renderArea.extent = { WIDTH, HEIGHT };
        rpBegin.clearValueCount = 1;
        rpBegin.pClearValues = &clearColor;

        vkCmdBeginRenderPass(cmd, &rpBegin, VK_SUBPASS_CONTENTS_INLINE);
        vkCmdEndRenderPass(cmd);

        vkEndCommandBuffer(cmd);

        VkSubmitInfo submit{};
        submit.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;

        VkSemaphore waitSemaphores[] = { imageAvailable };
        VkPipelineStageFlags stages[] = { VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT };

        submit.waitSemaphoreCount = 1;
        submit.pWaitSemaphores = waitSemaphores;
        submit.pWaitDstStageMask = stages;
        submit.commandBufferCount = 1;
        submit.pCommandBuffers = &cmd;

        VkSemaphore signalSemaphores[] = { renderFinished };
        submit.signalSemaphoreCount = 1;
        submit.pSignalSemaphores = signalSemaphores;

        vkQueueSubmit(graphicsQueue, 1, &submit, VK_NULL_HANDLE);

        VkPresentInfoKHR present{};
        present.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
        present.waitSemaphoreCount = 1;
        present.pWaitSemaphores = signalSemaphores;
        present.swapchainCount = 1;
        present.pSwapchains = &swapchain;
        present.pImageIndices = &imageIndex;

        vkQueuePresentKHR(graphicsQueue, &present);
    }

    return 0;
}
