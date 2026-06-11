#include <windows.h>
#include <cstdint>
#include <cstring>
#include <iostream>
using namespace std;
using DemoFunc = int (*)();
void funcxor(uint8_t* data,size_t size,uint8_t key)
{
    for (int i = 0; i < size;i++)
    {
        data[i] ^= key;
    }
}
int main()
{
    uint8_t key = 0x82;

    uint8_t code[] = {
     0x3A, 0xF9, 0x82, 0x82, 0x82,
     0x41
    };
    size_t size = sizeof(code);
    void* memory = VirtualAlloc//memory接收系统分配的内存
    (
       nullptr,//首地址,未定义则系统自动分配
        size,//虚拟内存的长度
        MEM_COMMIT | MEM_RESERVE,//内存的类型
        //RESERVE是保留一段虚拟地址空间（保留）
        //COMMIT是让这段地址真正分配物理/分页资源，可以读写使用。（提交）
        PAGE_READWRITE//内存的权限，read可读，write可写
    );
    memcpy(memory,code,size);
    uint8_t* mem_bytes = static_cast<uint8_t*>(memory);
    funcxor(mem_bytes, size, key);

    DWORD temp_protect = 0;
    VirtualProtect(memory,size, PAGE_EXECUTE_READ,&temp_protect);
    FlushInstructionCache(
        GetCurrentProcess(),
        memory,
        size
    );

    DemoFunc func = reinterpret_cast<DemoFunc>(memory);

    int result = func();

    cout << "result = " << result << endl;

    VirtualFree(memory, 0, MEM_RELEASE);

    return 0;
}
