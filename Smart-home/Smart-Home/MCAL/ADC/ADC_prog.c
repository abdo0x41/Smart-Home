#include "../../LIB/std_types.h"
#include "../../LIB/dio reg.h"
#include "../../LIB/bit calc.h"
#include "ADC_int.h"


void ADC_init(void)
{
	// Set ADC0 pin as input
	    SetPinDirection(PORTA, ADC0, INPUT);

	    // Enable ADC
	    SET_BIT(ADCSRA_REG, ADEN);

	    // Set division factor for ADC clock (16MHz / 128 = 125kHz, which is < 200kHz)
	    SET_BIT(ADCSRA_REG, ADPS0);
	    SET_BIT(ADCSRA_REG, ADPS1);
	    SET_BIT(ADCSRA_REG, ADPS2);

	    // Set reference voltage to AVcc with external capacitor at AREF pin
	    SET_BIT(ADMUX_REG, REFS0);
	    CLR_BIT(ADMUX_REG, REFS1);



}

u16 ADC_prog(u8 channel)
{

    u16 AdcH, AdcL;

    // Select ADC channel by clearing the previous channel bits and setting the new channel
    ADMUX_REG = (ADMUX_REG & 0xE0) | (channel & 0x1F);

    // Start conversion
    SET_BIT(ADCSRA_REG, ADSC);

    // Wait for conversion to complete (ADIF becomes 1)
    while((GET_BIT(ADCSRA_REG, ADIF)) == 0);

    // Clear the ADC interrupt flag by writing 1 to it
    SET_BIT(ADCSRA_REG, ADIF);

    // Read the ADC result (ADCL must be read first, then ADCH)
    AdcL = (u16)ADCL_REG;
    AdcH = (u16)ADCH_REG * 256;

    // Combine the high and low bytes of the ADC result
    u16 ADC = AdcL + AdcH;

    return ADC;
}
