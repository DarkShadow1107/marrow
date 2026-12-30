#include <stdint.h>
#include <stddef.h>
#include <string.h>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

/* Minimal standard Vulkan 1.0/1.1 ABI types (zero Vulkan SDK headers needed) */
typedef uint32_t VkFlags;
typedef uint32_t VkBool32;
typedef int32_t  VkResult;
typedef void*    VkInstance;
typedef void*    VkPhysicalDevice;
typedef void     (*PFN_vkVoidFunction)(void);

#define VK_SUCCESS 0
#define VK_STRUCTURE_TYPE_APPLICATION_INFO 0
#define VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO 1
#define VK_API_VERSION_1_0 ((1u << 22) | (0u << 12) | 0u)
#define VK_QUEUE_COMPUTE_BIT 0x00000002u
#define VK_MAX_PHYSICAL_DEVICE_NAME_SIZE 256
#define VK_UUID_SIZE 16

typedef struct VkApplicationInfo {
    int32_t     sType;
    const void* pNext;
    const char* pApplicationName;
    uint32_t    applicationVersion;
    const char* pEngineName;
    uint32_t    engineVersion;
    uint32_t    apiVersion;
} VkApplicationInfo;

typedef struct VkInstanceCreateInfo {
    int32_t                  sType;
    const void*              pNext;
    VkFlags                  flags;
    const VkApplicationInfo* pApplicationInfo;
    uint32_t                 enabledLayerCount;
    const char* const*       ppEnabledLayerNames;
    uint32_t                 enabledExtensionCount;
    const char* const*       ppEnabledExtensionNames;
} VkInstanceCreateInfo;

typedef struct VkPhysicalDeviceLimits {
    uint8_t opaque[504];
} VkPhysicalDeviceLimits;

typedef struct VkPhysicalDeviceSparseProperties {
    VkBool32 residencyStandard2DBlockShape;
    VkBool32 residencyStandard2DMultisampleBlockShape;
    VkBool32 residencyStandard3DBlockShape;
    VkBool32 residencyAlignedMipSize;
    VkBool32 residencyNonResidentStrict;
} VkPhysicalDeviceSparseProperties;

typedef struct VkPhysicalDeviceProperties {
    uint32_t                         apiVersion;
    uint32_t                         driverVersion;
    uint32_t                         vendorID;
    uint32_t                         deviceID;
    uint32_t                         deviceType;
    char                             deviceName[VK_MAX_PHYSICAL_DEVICE_NAME_SIZE];
    uint8_t                          pipelineCacheUUID[VK_UUID_SIZE];
    VkPhysicalDeviceLimits           limits;
    VkPhysicalDeviceSparseProperties sparseProperties;
} VkPhysicalDeviceProperties;

typedef struct VkExtent3D {
    uint32_t width;
    uint32_t height;
    uint32_t depth;
} VkExtent3D;

typedef struct VkQueueFamilyProperties {
    VkFlags    queueFlags;
    uint32_t   queueCount;
    uint32_t   timestampValidBits;
    VkExtent3D minImageTransferGranularity;
} VkQueueFamilyProperties;

typedef PFN_vkVoidFunction (WINAPI *PFN_vkGetInstanceProcAddr)(VkInstance, const char*);
typedef VkResult (WINAPI *PFN_vkCreateInstance)(const VkInstanceCreateInfo*, const void*, VkInstance*);
typedef void (WINAPI *PFN_vkDestroyInstance)(VkInstance, const void*);
typedef VkResult (WINAPI *PFN_vkEnumeratePhysicalDevices)(VkInstance, uint32_t*, VkPhysicalDevice*);
typedef void (WINAPI *PFN_vkGetPhysicalDeviceProperties)(VkPhysicalDevice, VkPhysicalDeviceProperties*);
typedef void (WINAPI *PFN_vkGetPhysicalDeviceQueueFamilyProperties)(VkPhysicalDevice, uint32_t*, VkQueueFamilyProperties*);

static HMODULE g_vk_dll = NULL;
static PFN_vkGetInstanceProcAddr g_vkGetInstanceProcAddr = NULL;
static int g_vk_probed = 0;

static int marrow_vk_load_loader(void) {
    if (!g_vk_probed) {
        g_vk_probed = 1;
        g_vk_dll = LoadLibraryA("vulkan-1.dll");
        if (g_vk_dll != NULL) {
            g_vkGetInstanceProcAddr = (PFN_vkGetInstanceProcAddr)GetProcAddress(g_vk_dll, "vkGetInstanceProcAddr");
        }
    }
    return (g_vk_dll != NULL && g_vkGetInstanceProcAddr != NULL) ? 1 : 0;
}

int32_t marrow_vk_is_available(void) {
    return marrow_vk_load_loader();
}

uint64_t marrow_vk_create_instance(void) {
    if (!marrow_vk_load_loader()) {
        return 0u;
    }
    PFN_vkCreateInstance pCreate = (PFN_vkCreateInstance)g_vkGetInstanceProcAddr(NULL, "vkCreateInstance");
    if (pCreate == NULL) {
        return 0u;
    }
    VkApplicationInfo app;
    memset(&app, 0, sizeof(app));
    app.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    app.pApplicationName = "Marrow";
    app.applicationVersion = 0x00000202u;
    app.pEngineName = "marrow.gfx";
    app.engineVersion = 0x00000202u;
    app.apiVersion = VK_API_VERSION_1_0;

    VkInstanceCreateInfo ci;
    memset(&ci, 0, sizeof(ci));
    ci.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    ci.pApplicationInfo = &app;

    VkInstance inst = NULL;
    VkResult res = pCreate(&ci, NULL, &inst);
    if (res != VK_SUCCESS || inst == NULL) {
        return 0u;
    }
    return (uint64_t)(uintptr_t)inst;
}

void marrow_vk_destroy_instance(uint64_t inst_raw) {
    if (inst_raw == 0u || !marrow_vk_load_loader()) {
        return;
    }
    VkInstance inst = (VkInstance)(uintptr_t)inst_raw;
    PFN_vkDestroyInstance pDestroy = (PFN_vkDestroyInstance)g_vkGetInstanceProcAddr(inst, "vkDestroyInstance");
    if (pDestroy != NULL) {
        pDestroy(inst, NULL);
    }
}

uint32_t marrow_vk_device_count(uint64_t inst_raw) {
    if (inst_raw == 0u || !marrow_vk_load_loader()) {
        return 0u;
    }
    VkInstance inst = (VkInstance)(uintptr_t)inst_raw;
    PFN_vkEnumeratePhysicalDevices pEnum = (PFN_vkEnumeratePhysicalDevices)g_vkGetInstanceProcAddr(inst, "vkEnumeratePhysicalDevices");
    if (pEnum == NULL) {
        return 0u;
    }
    uint32_t count = 0u;
    if (pEnum(inst, &count, NULL) != VK_SUCCESS) {
        return 0u;
    }
    return count;
}

static VkPhysicalDevice marrow_vk_get_phys(VkInstance inst, uint32_t index) {
    PFN_vkEnumeratePhysicalDevices pEnum = (PFN_vkEnumeratePhysicalDevices)g_vkGetInstanceProcAddr(inst, "vkEnumeratePhysicalDevices");
    if (pEnum == NULL) {
        return NULL;
    }
    VkPhysicalDevice devs[16];
    uint32_t count = 16u;
    VkResult r = pEnum(inst, &count, devs);
    if ((r != VK_SUCCESS && r != 5 /* VK_INCOMPLETE */) || index >= count) {
        return NULL;
    }
    return devs[index];
}

uint32_t marrow_vk_device_api_version(uint64_t inst_raw, uint32_t index) {
    if (inst_raw == 0u || !marrow_vk_load_loader()) return 0u;
    VkInstance inst = (VkInstance)(uintptr_t)inst_raw;
    VkPhysicalDevice pd = marrow_vk_get_phys(inst, index);
    if (pd == NULL) return 0u;
    PFN_vkGetPhysicalDeviceProperties pProps = (PFN_vkGetPhysicalDeviceProperties)g_vkGetInstanceProcAddr(inst, "vkGetPhysicalDeviceProperties");
    if (pProps == NULL) return 0u;
    VkPhysicalDeviceProperties props;
    memset(&props, 0, sizeof(props));
    pProps(pd, &props);
    return props.apiVersion;
}

uint32_t marrow_vk_device_type(uint64_t inst_raw, uint32_t index) {
    if (inst_raw == 0u || !marrow_vk_load_loader()) return 0u;
    VkInstance inst = (VkInstance)(uintptr_t)inst_raw;
    VkPhysicalDevice pd = marrow_vk_get_phys(inst, index);
    if (pd == NULL) return 0u;
    PFN_vkGetPhysicalDeviceProperties pProps = (PFN_vkGetPhysicalDeviceProperties)g_vkGetInstanceProcAddr(inst, "vkGetPhysicalDeviceProperties");
    if (pProps == NULL) return 0u;
    VkPhysicalDeviceProperties props;
    memset(&props, 0, sizeof(props));
    pProps(pd, &props);
    return props.deviceType;
}

int32_t marrow_vk_device_has_compute(uint64_t inst_raw, uint32_t index) {
    if (inst_raw == 0u || !marrow_vk_load_loader()) return 0;
    VkInstance inst = (VkInstance)(uintptr_t)inst_raw;
    VkPhysicalDevice pd = marrow_vk_get_phys(inst, index);
    if (pd == NULL) return 0;
    PFN_vkGetPhysicalDeviceQueueFamilyProperties pQ = (PFN_vkGetPhysicalDeviceQueueFamilyProperties)g_vkGetInstanceProcAddr(inst, "vkGetPhysicalDeviceQueueFamilyProperties");
    if (pQ == NULL) return 0;
    VkQueueFamilyProperties qf[32];
    uint32_t count = 32u;
    pQ(pd, &count, qf);
    for (uint32_t i = 0u; i < count; i++) {
        if ((qf[i].queueFlags & VK_QUEUE_COMPUTE_BIT) != 0u) {
            return 1;
        }
    }
    return 0;
}

int32_t marrow_vk_device_name(uint64_t inst_raw, uint32_t index, uint8_t* out_buf, size_t out_cap) {
    if (inst_raw == 0u || out_buf == NULL || out_cap == 0 || !marrow_vk_load_loader()) {
        return 0;
    }
    VkInstance inst = (VkInstance)(uintptr_t)inst_raw;
    VkPhysicalDevice pd = marrow_vk_get_phys(inst, index);
    if (pd == NULL) return 0;
    PFN_vkGetPhysicalDeviceProperties pProps = (PFN_vkGetPhysicalDeviceProperties)g_vkGetInstanceProcAddr(inst, "vkGetPhysicalDeviceProperties");
    if (pProps == NULL) return 0;
    VkPhysicalDeviceProperties props;
    memset(&props, 0, sizeof(props));
    pProps(pd, &props);
    size_t len = strlen(props.deviceName);
    if (len > out_cap) len = out_cap;
    memcpy(out_buf, props.deviceName, len);
    return (int32_t)len;
}

#else

int32_t marrow_vk_is_available(void) { return 0; }
uint64_t marrow_vk_create_instance(void) { return 0u; }
void marrow_vk_destroy_instance(uint64_t inst_raw) { (void)inst_raw; }
uint32_t marrow_vk_device_count(uint64_t inst_raw) { (void)inst_raw; return 0u; }
uint32_t marrow_vk_device_api_version(uint64_t inst_raw, uint32_t index) { (void)inst_raw; (void)index; return 0u; }
uint32_t marrow_vk_device_type(uint64_t inst_raw, uint32_t index) { (void)inst_raw; (void)index; return 0u; }
int32_t marrow_vk_device_has_compute(uint64_t inst_raw, uint32_t index) { (void)inst_raw; (void)index; return 0; }
int32_t marrow_vk_device_name(uint64_t inst_raw, uint32_t index, uint8_t* out_buf, size_t out_cap) {
    (void)inst_raw; (void)index; (void)out_buf; (void)out_cap; return 0;
}

#endif
