#include "../../LIB/std_types.h"
#include "../../LIB/bit calc.h"
#include "../../LIB/dio reg.h"
#include "GPIO_int.h"



void SetPinDirection(u8 PORT, u8 PIN, u8 Direction)
{

    if(PORT < 4 && PIN < 8)
    {
        if(Direction == OUTPUT)
        {
            switch (PORT)
            {
                case PORTA: SET_BIT(DDRA_REG, PIN); break;
                case PORTB: SET_BIT(DDRB_REG, PIN); break;
                case PORTC: SET_BIT(DDRC_REG, PIN); break;
                case PORTD: SET_BIT(DDRD_REG, PIN); break;
            }
        }
        else if(Direction == INPUT)
        {
            switch (PORT)
            {
                case PORTA: CLR_BIT(DDRA_REG, PIN); break;
                case PORTB: CLR_BIT(DDRB_REG, PIN); break;
                case PORTC: CLR_BIT(DDRC_REG, PIN); break;
                case PORTD: CLR_BIT(DDRD_REG, PIN); break;
            }
        }
        else /* Do nothing */;
    }
    else /* Do nothing */;

}// End SetPinDirection 

void SetPinValue(u8 PORT, u8 PIN, u8 VALUE)
{

    if(PORT < 4 && PIN < 8)
    {
        if(VALUE == HIGH)
        {
            switch(PORT)
            {
                case PORTA: SET_BIT(PORTA_REG, PIN); break;
                case PORTB: SET_BIT(PORTB_REG, PIN); break;
                case PORTC: SET_BIT(PORTC_REG, PIN); break;
                case PORTD: SET_BIT(PORTD_REG, PIN); break;
            }
        }
        else if(VALUE == LOW)
        {
            switch(PORT)
            {
                case PORTA: CLR_BIT(PORTA_REG, PIN); break;
                case PORTB: CLR_BIT(PORTB_REG, PIN); break;
                case PORTC: CLR_BIT(PORTC_REG, PIN); break;
                case PORTD: CLR_BIT(PORTD_REG, PIN); break; 
            }

        }

    }

}// End SetPinValue

u8   GetPinValue(u8 PORT, u8 PIN)
{

    if(PORT < 4 && PIN < 8)
    {
        switch(PORT)
        {
            case PORTA: return GET_BIT(PINA_REG, PIN); break;
            case PORTB: return GET_BIT(PINB_REG, PIN); break;
            case PORTC: return GET_BIT(PINC_REG, PIN); break;
            case PORTD: return GET_BIT(PIND_REG, PIN); break;
        }
    }
    
    return ERROR_VALUE;

}// End GetPinValue

void SetPortDirection(u8 PORT, u8 DIRECTION)
{
    if(PORT < 4)
    {
        switch(PORT)
        {
            case PORTA:  DDRA_REG = DIRECTION; break;
            case PORTB:  DDRB_REG = DIRECTION; break;
            case PORTC:  DDRC_REG = DIRECTION; break;
            case PORTD:  DDRD_REG = DIRECTION; break;
        }
    }
}

void SetPortValue(u8 PORT, u8 Value)
{

    if(PORT < 4)
    {
        switch(PORT)
        {
            case PORTA:  PORTA_REG = Value; break;
            case PORTB:  PORTB_REG = Value; break;
            case PORTC:  PORTC_REG = Value; break;
            case PORTD:  PORTD_REG = Value; break; 
        }
    }
    else 
    {
        /* Do Nothing */
    }
}

u8   GetPortValue(u8 Port)
{
    u8 value = 0;

    if(Port < 4)
    {
        switch(Port)
        {
            case PORTA:  value = PORTA_REG; break;
            case PORTB:  value = PORTB_REG; break;
            case PORTC:  value = PORTC_REG; break;
            case PORTD:  value = PORTD_REG; break;
          
        }
    }

    return value;
}
