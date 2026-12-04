#include <lib/x86.h>

#include "import.h"

#define PAGESIZE      4096
#define PDIRSIZE      (PAGESIZE * 1024)
#define VM_USERLO     0x40000000
#define VM_USERHI     0xF0000000
#define VM_USERLO_PDE (VM_USERLO / PDIRSIZE)
#define VM_USERHI_PDE (VM_USERHI / PDIRSIZE)

// Split a virtual address: top 10 bits = directory index, next 10 = table index.
#define PDX(va)       (((va) >> 22) & 0x3FF)
#define PTX(va)       (((va) >> 12) & 0x3FF)

/**
 * Returns the page table entry corresponding to the virtual address,
 * according to the page structure of process # [proc_index].
 * Returns 0 if the mapping does not exist.
 */
unsigned int get_ptbl_entry_by_va(unsigned int proc_index, unsigned int vaddr)
{
    // TODO [Lab 3]
    unsigned int pde_index = PDX(vaddr);
    unsigned int pte_index = PTX(vaddr);

    // No page table behind this directory entry: the mapping does not exist.
    if ((get_pdir_entry(proc_index, pde_index) & PTE_P) == 0)
        return 0;

    return get_ptbl_entry(proc_index, pde_index, pte_index);
}

// Returns the page directory entry corresponding to the given virtual address.
unsigned int get_pdir_entry_by_va(unsigned int proc_index, unsigned int vaddr)
{
    // TODO [Lab 3]
    return get_pdir_entry(proc_index, PDX(vaddr));
}

// Removes the page table entry for the given virtual address.
void rmv_ptbl_entry_by_va(unsigned int proc_index, unsigned int vaddr)
{
    // TODO [Lab 3]
    // Only touch the page table if it actually exists.
    if ((get_pdir_entry(proc_index, PDX(vaddr)) & PTE_P) == 0)
        return;

    rmv_ptbl_entry(proc_index, PDX(vaddr), PTX(vaddr));
}

// Removes the page directory entry for the given virtual address.
void rmv_pdir_entry_by_va(unsigned int proc_index, unsigned int vaddr)
{
    // TODO [Lab 3]
    rmv_pdir_entry(proc_index, PDX(vaddr));
}

// Maps the virtual address [vaddr] to the physical page # [page_index] with permission [perm].
// You do not need to worry about the page directory entry. just map the page table entry.
void set_ptbl_entry_by_va(unsigned int proc_index, unsigned int vaddr,
                          unsigned int page_index, unsigned int perm)
{
    // TODO [Lab 3]
    set_ptbl_entry(proc_index, PDX(vaddr), PTX(vaddr), page_index, perm);
}

// Registers the mapping from [vaddr] to physical page # [page_index] in the page directory.
void set_pdir_entry_by_va(unsigned int proc_index, unsigned int vaddr,
                          unsigned int page_index)
{
    // TODO [Lab 3]
    set_pdir_entry(proc_index, PDX(vaddr), page_index);
}

// Initializes the identity page table.
// The permission for the kernel memory should be PTE_P, PTE_W, and PTE_G,
// While the permission for the rest should be PTE_P and PTE_W.
void idptbl_init(unsigned int mbi_addr)
{
    // TODO [Lab 3]: Define your local variables here.
    unsigned int pde_index, pte_index, perm;

    container_init(mbi_addr);

    // TODO [Lab 3]
    for (pde_index = 0; pde_index < 1024; pde_index++) {
        // Kernel memory (below VM_USERLO or at/above VM_USERHI) is global:
        // its TLB entries survive a CR3 switch, since every process maps it
        // the same way.
        if (pde_index < VM_USERLO_PDE || pde_index >= VM_USERHI_PDE)
            perm = PTE_P | PTE_W | PTE_G;
        else
            perm = PTE_P | PTE_W;

        for (pte_index = 0; pte_index < 1024; pte_index++)
            set_ptbl_entry_identity(pde_index, pte_index, perm);
    }
}
