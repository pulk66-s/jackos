#include "kernel/Kernel.hpp"

// Check if the compiler thinks you are targeting the wrong operating system.
#if defined(__linux__)
#error "You are not using a cross-compiler, you will most certainly run into trouble"
#endif

// This OS will only work for the 32-bit ix86 targets.
#if !defined(__i386__)
#error "This OS needs to be compiled with a ix86-elf compiler"
#endif

/**
 * @brief      The kernel entry point
 * Extern is used to tell the compiler that the function is defined elsewhere.
 * The kernel_main function is called by the assembly code.
*/
extern "C"
{
	typedef void (*constructor_t)(void);
	extern constructor_t __init_array_start[];
	extern constructor_t __init_array_end[];

	/**
	 * @brief      Run the global C++ constructors (e.g. the Kernel singleton
	 * in Kernel.cpp). Nothing else calls them in a freestanding kernel.
	*/
	static void call_constructors(void)
	{
		for (constructor_t *ctor = __init_array_start; ctor < __init_array_end; ctor++)
			(*ctor)();
	}

	void kernel_main(void)
	{
		call_constructors();

		Kernel *kernel = Kernel::getKernel();

		kernel->run();
		for (;;);
	}
}