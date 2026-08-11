/* SPDX-License-Identifier: GPL-2.0-or-later */
#ifndef NVK_X0_INTEROP_H
#define NVK_X0_INTEROP_H 1

#include <stdbool.h>
#include <stdint.h>
#include <vulkan/vulkan.h>
#include <switch/nvidia/fence.h>
#include <switch/nvidia/ioctl.h>

struct nvk_x0_nvmap_info {
   uint32_t id;
   uint32_t handle;
   uint64_t size_B;
};

struct nvk_x0_channel_error {
   uint32_t notification;
   uint32_t type;
   uint32_t info[8];
};

VkResult nvk_x0_get_memory_nvmap_info(VkDeviceMemory memory,
                                      struct nvk_x0_nvmap_info *info);
VkResult nvk_x0_import_nvmap_memory(VkDevice device,
                                    const struct nvk_x0_nvmap_info *info,
                                    uint32_t memory_type_index,
                                    VkDeviceMemory *memory_out);
VkResult nvk_x0_queue_wait_nv_fence(VkQueue queue, const NvFence *fence);
VkResult nvk_x0_queue_get_last_nv_fence(VkQueue queue, NvFence *fence_out);
uint32_t nvk_x0_queue_syncpoint_id(VkQueue queue);
VkResult nvk_x0_queue_get_channel_error(VkQueue queue,
                                        struct nvk_x0_channel_error *error_out);

#endif
