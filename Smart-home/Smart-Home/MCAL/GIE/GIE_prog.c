#include "GIE_int.h"
#include "../../LIB/dio reg.h"
#include "../../LIB/bit calc.h"


void GIE_Enable(void)
{
	SET_BIT(SREG_REG,GIE_BIT);
}

void GIE_Disable(void)
{
	CLR_BIT(SREG_REG,GIE_BIT);

}
