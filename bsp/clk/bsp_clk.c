#include "bsp_clk.h"

/*
 * @description	: 使能I.MX6ULL所有外设时钟
 * @param 		: void
 * @return 		: void
 */
void clk_enable(void) {
	CCM->CCGR0 = 0XFFFFFFFF;
	CCM->CCGR1 = 0XFFFFFFFF;
	CCM->CCGR2 = 0XFFFFFFFF;
	CCM->CCGR3 = 0XFFFFFFFF;
	CCM->CCGR4 = 0XFFFFFFFF;
	CCM->CCGR5 = 0XFFFFFFFF;
	CCM->CCGR6 = 0XFFFFFFFF;
    return;
}