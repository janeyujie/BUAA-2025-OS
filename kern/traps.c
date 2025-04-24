#include <env.h>
#include <pmap.h>
#include <printk.h>
#include <trap.h>

extern void handle_int(void);
extern void handle_tlb(void);
extern void handle_sys(void);
extern void handle_mod(void);
extern void handle_reserved(void);
// 声明 handle 函数
extern void handle_adel(void);
extern void handle_ades(void);

void (*exception_handlers[32])(void) = {
    [0 ... 31] = handle_reserved,
    [0] = handle_int,
    [2 ... 3] = handle_tlb,
    [4] = handle_adel,
    [5] = handle_ades,
#if !defined(LAB) || LAB >= 4
    [1] = handle_mod,
    [8] = handle_sys,
#endif
};

/* Overview:
 *   The fallback handler when an unknown exception code is encountered.
 *   'genex.S' wraps this function in 'handle_reserved'.
 */
void do_reserved(struct Trapframe *tf) {
	print_tf(tf);
	panic("Unknown ExcCode %2d", (tf->cp0_cause >> 2) & 0x1f);
}

void do_adel(struct Trapframe *tf) {
 	// 在此实现相应操作以使修改后指令符合要求
	u_long addr = tf->cp0_cp0_epc;
	Pte *pte;
	struct Page *pp = page_lookup(curenv->env_pgdir, addr, &pte);
	u_long kva = page2kva(pp) | (addr & 0xfff);

	u_int old_inst = *((u_int *)kva);
	printk("inst: %x\n", old_inst);
	u_int inst = old_inst & ~0x3;
	printk("AdEL handled, new imm is : %04x\n", inst & 0xffff);
	u_int imm = inst & 0xffff;
	u_int regbase = (inst >> 21) & ((1 << 5)-1);
	u_int regrt = (inst >> 16) & ((1 << 5)-1);
	printk("base:%x, rt:%x, imm:%x\n", tf->regs[regbase], tf->regs[regrt],imm);
	tf->regs[regrt] = tf->regs[regbase] + imm;
	//PTE_ADDR(pte) = imm
	tf->cp0_epc += 4;
}

void do_ades(struct Trapframe *tf) {
 	// 在此实现相应操作以使修改后指令符合要求
	u_long addr = tf->cp0_epc;
	struct Page *pp = page_lookup(curenv->env_pgdir, addr, NULL);
	u_long kva = page2kva(pp) | (addr & 0xfff);

	u_int old_inst = *((u_int *)kva);
	u_int inst = old_inst & ~0x3;
	printk("AdES handled, new imm is : %04x\n", inst & 0xffff);
	u_int imm = inst & 0xffff;
	u_int regbase = (inst >> 21) & ((1 << 5)-1);
	u_int regrt = (inst >> 16) & ((1 << 5)-1);
	tf->regs[regbase + imm] = tf->regs[regrt];
	

	tf->cp0_epc += 4;
}
