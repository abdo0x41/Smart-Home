#include "../../LIB/bit calc.h"
#include "../../LIB/dio reg.h"
#include "../../LIB/std_types.h"
#include "EXTI_int.h"


void EXTI_Init( void )
{
	/**************** External interrupt 0 *******************/
	#ifdef EXTI_LINE0_ENABLE
		SET_BIT(GICR_REG, INT0);
	#if EXTI_LINE0_MODE == EXTI_LOW_LEVEL
		CLR_BIT(MCUCR_REG, ISC00);
		CLR_BIT(MCUCR_REG, ISC01);
	#elif EXTI_LINE0_MODE == EXTI_ON_CHANGE
		SET_BIT(MCUCR_REG, ISC00);
		CLR_BIT(MCUCR_REG, ISC01);
	#elif EXTI_LINE0_MODE == EXTI_FALLING_EDGE
		CLR_BIT(MCUCR_REG, ISC00);
		SET_BIT(MCUCR_REG, ISC01);
	#elif EXTI_LINE0_MODE == EXTI_RISING_EDGE
		SET_BIT(MCUCR_REG, ISC00);
		SET_BIT(MCUCR_REG, ISC01);
	#endif
	#endif

		/*EXTERNAL INTERRUPT 1*/

	#ifdef EXTI_LINE1_ENABLE
		SET_BIT(GICR_REG, INT1);
	#if EXTI_LINE1_MODE == EXTI_LOW_LEVEL
		CLR_BIT(MCUCR_REG, ISC10);
		CLR_BIT(MCUCR_REG, ISC11);
	#elif EXTI_LINE1_MODE == EXTI_ON_CHANGE
		SET_BIT(MCUCR_REG, ISC10);
		CLR_BIT(MCUCR_REG, ISC11);
	#elif EXTI_LINE1_MODE == EXTI_FALLING_EDGE
		CLR_BIT(MCUCR_REG, ISC10);
		SET_BIT(MCUCR_REG, ISC11);
	#elif EXTI_LINE1_MODE == EXTI_RISING_EDGE
		SET_BIT(MCUCR_REG, ISC10);
		SET_BIT(MCUCR_REG, ISC11);
	#endif
	#endif

		/*EXTERNAL INTERRUPT 2*/
		#ifdef EXTI_LINE2_ENABLE
			SET_BIT(GICR_REG,INT2);
		#if EXTI_LINE2_MODE == EXTI_FALLING_EDGE
			CLR_BIT(MCUCSR_REG,ISC2);
		#elif EXTI_LINE2_MODE == EXTI_RISING_EDGE
			SET_BIT(MCUCSR_REG,ISC2);
		#endif
		#endif


}

void EXTI_Enable( u8 SenseMode , u8 Line)
{
	switch(Line)
	{
		case EXTI_LINE0: SET_BIT(GICR_REG, INT0);

		switch(SenseMode)
		{
			case EXTI_LOW_LEVEL:  CLR_BIT(MCUCR_REG, ISC00);  CLR_BIT(MCUCR_REG, ISC01); break;
			case EXTI_ON_CHANGE:  SET_BIT(MCUCR_REG, ISC00);  CLR_BIT(MCUCR_REG, ISC01); break;
			case EXTI_FALLING_EDGE:  CLR_BIT(MCUCR_REG, ISC00);  SET_BIT(MCUCR_REG, ISC01); break;
			case EXTI_RISING_EDGE:  SET_BIT(MCUCR_REG, ISC00);  SET_BIT(MCUCR_REG, ISC01);  break;
		}
		break;

/***************************** External Interrupt 1 *************************************/
		case EXTI_LINE1:	SET_BIT(GICR_REG, INT1);

		switch(SenseMode)
		{
			case EXTI_LOW_LEVEL:  CLR_BIT(MCUCR_REG, ISC10); CLR_BIT(MCUCR_REG, ISC11); break;
			case EXTI_ON_CHANGE:  SET_BIT(MCUCR_REG, ISC10); CLR_BIT(MCUCR_REG, ISC11); break;
			case EXTI_FALLING_EDGE:  CLR_BIT(MCUCR_REG, ISC10); SET_BIT(MCUCR_REG, ISC11); break;
			case EXTI_RISING_EDGE:  SET_BIT(MCUCR_REG, ISC10); SET_BIT(MCUCR_REG, ISC11); break;

		}
		break;

/***************************** External Interrupt 2 *************************************/

		case EXTI_LINE2: 	SET_BIT(GICR_REG, INT2);

		switch(SenseMode)
		{
			case EXTI_FALLING_EDGE:		CLR_BIT(MCUCSR_REG, ISC2); break;
			case EXTI_RISING_EDGE:		SET_BIT(MCUCSR_REG, ISC2); break;

		}
		break;
	}
}

void EXTI_Disable( u8 Line )
{
	switch (Line) {
		case EXTI_LINE0:
			CLR_BIT(GICR_REG, INT0);
			break;
		case EXTI_LINE1:
			CLR_BIT(GICR_REG, INT1);
			break;
		case EXTI_LINE2:
			CLR_BIT(GICR_REG, INT2);
			break;
		}
}

void EXTI_ClearFlag( u8 Line )
{
	switch (Line)
	{
		case EXTI_LINE0:
			SET_BIT(GIFR_REG, INTF0);
			break;
		case EXTI_LINE1:
			SET_BIT(GIFR_REG, INTF1);
			break;
		case EXTI_LINE2:
			SET_BIT(GIFR_REG, INT2);
			break;
		}
}

void (*EXTI_CallVecT[3])(void) = {NULL};

void EXTI_CallISR( void (*pCallISR) (void) , u8 EXTILine)
{
	if(pCallISR != NULL)
	{
		EXTI_CallVecT[EXTILine] = pCallISR;
	}
}

void __vector_1(void)
{
	if (EXTI_CallVecT[0] != NULL)
	{
		EXTI_CallVecT[0]();
		EXTI_ClearFlag(EXTI_LINE0);
	}
}

void __vector_2(void)
{
	if (EXTI_CallVecT[1] != NULL)
	{
		EXTI_CallVecT[1]();
		EXTI_ClearFlag(EXTI_LINE1);
	}
}

void __vector_3(void)
{
	if (EXTI_CallVecT[2] != NULL)
	{
		EXTI_CallVecT[2]();
		EXTI_ClearFlag(EXTI_LINE2);

	}
}


