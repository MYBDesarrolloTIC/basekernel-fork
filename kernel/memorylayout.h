/*
Copyright (C) 2015-2019 The University of Notre Dame
This software is distributed under the GNU General Public License.
See the file LICENSE for details.
*/

/*
This file describes the basic memory layout of the x86-64 machine,
and is included by both C and assembly code, so it can only
contain #defines.

For x86-64, we use the higher half kernel pattern with canonical addresses.
*/

/*
The bootblock is loaded at the fixed address of 0x7c00,
which is a constant defined by the PC hardware.
*/

#define BOOTBLOCK_START   0x7c00

/*
Initial stack for bootstrap (before switching to 64-bit).
We use a location in low memory that is safe to use.
*/

#define REAL_MODE_STACK   0x7000

/*
For x86-64 long mode, the kernel runs in the higher half of the address space.
We map kernel memory starting at 0xFFFFFFFF80000000 (canonical address).
*/

#define KERNEL_VIRT_START 0xFFFFFFFF80000000ULL
#define KERNEL_PHYS_START 0x00100000UL  /* 1MB - where bootloader loads kernel */

/*
Initial paging structures are placed right after the kernel.
We need:
- PML4 table (4KB)
- PDPT (Page Directory Pointer Table) (4KB)
- PD (Page Directory) (4KB)
- PT (Page Table) (4KB) - for initial kernel code
*/

#define PAGING_START      0x10000UL  /* Right after bootblock */
#define PAGING_SIZE       0x4000UL   /* 16KB for paging structures */

/*
Kernel code starts at 1MB in physical memory.
The bootblock loads the kernel here.
*/

#define KERNEL_SIZE_OFFSET 20

/*
Following the kernel code is a direct mapped memory area
set aside for kmalloc() which implements a list of small
memory allocations for internal kernel purposes.
*/

#define KMALLOC_START  0x100000UL   /* 1MB boundary */
#define KMALLOC_LENGTH 0x100000UL   /* 1MB for kernel allocations */

/*
Main memory starts at the 2MB boundary following the kmalloc area.
This area is tracked by memory.c and used for allocatable pages, which can
be consumed by either the kernel or user processes.  The end of
main memory is determined dynamically at bootup time.
*/

#define MAIN_MEMORY_START  0x200000UL

/*
Interrupt/exception stack - in kernel high memory.
We allocate this in the kernel virtual address space.
*/

#define INTERRUPT_STACK_SIZE 0x4000UL /* 16KB stack */
#define INTERRUPT_STACK_TOP  (KERNEL_VIRT_START + 0x10000UL)

/*
User-mode address space begins at 0x400000 (4MB in user space).
User-mode stack starts at 0x7FFFFFFF and grows downward.
Addresses from 0 to 0x00007FFFFFFFFFFF are user mode.
Addresses from 0xFFFF800000000000 and above are kernel mode (canonical).
*/

#define PROCESS_ENTRY_POINT 0x400000UL
#define PROCESS_STACK_INIT  0x7FFFFFFUL

/*
Page size is 4KB for regular paging
*/
#define PAGE_SIZE 0x1000UL
#define PAGE_SHIFT 12
