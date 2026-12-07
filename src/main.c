/*
 * Gas Sensor.c
 *
 * Created: 01/02/2021 3:44:26 pm
 *
 * Owner : IDAMA CLINTON
 * Author : OBIANOM EKENEDIRICHUKWU NELSON
 */ 

#define F_CPU 16000000L
#include <avr/io.h>
#include <util/delay.h>
#include <stdio.h>
#include <string.h>

#define rs_high() PORTC |= (1 << 4)
#define rs_low() PORTC &= ~(1 << 4)

#define en_high() PORTC |= (1 << 5)
#define en_low() PORTC &= ~(1 << 5)

#define lcdport PORTD

#define mq5_1 0x02
#define mq5_2 0x03
#define rvgas 0x00

#define buzz_high() PORTB |= (1 << 2)
#define buzz_low() PORTB &= ~(1 << 2)

#define valve_high() PORTB |= (1 << 3)
#define valve_low() PORTB &= ~(1 << 3)

void lcd_cmd(unsigned char cmd)
{
	lcdport = cmd;
	rs_low();
	en_high();
	_delay_ms(1);
	en_low();
}

void lcd_data(unsigned char data)
{
	lcdport = data;
	rs_high();
	en_high();
	_delay_ms(1);
	en_low();
}

void lcd_init()
{
	lcd_cmd(0x38); _delay_ms(5);
	lcd_cmd(0x02); _delay_ms(5);
	lcd_cmd(0x01); _delay_ms(5);
	lcd_cmd(0x0C); _delay_ms(5);
	lcd_cmd(0x06); _delay_ms(5);
	lcd_cmd(0x80); _delay_ms(5);
}

void lcd_curs(int crs1, int crs2){
	switch(crs1){
		case 1 :
		switch(crs2){
			case 1 :
				lcd_cmd(0x80);
				break;
			case 2 :
				lcd_cmd(0x81);
				break;
			case 3 :
				lcd_cmd(0x82);
				break;
			case 4 :
				lcd_cmd(0x83);
				break;
			case 5 :
				lcd_cmd(0x84);
				break;
			case 6 :
				lcd_cmd(0x85);
				break;
			case 7 :
				lcd_cmd(0x86);
				break;
			case 8 :
				lcd_cmd(0x87);
				break;
			case 9 :
				lcd_cmd(0x88);
				break;
			case 10 :
				lcd_cmd(0x89);
				break;
			case 11 :
				lcd_cmd(0x8A);
				break;
			case 12 :
				lcd_cmd(0x8B);
				break;
			case 13 :
				lcd_cmd(0x8C);
				break;
			case 14 :
				lcd_cmd(0x8D);
				break;
			case 15 :
				lcd_cmd(0x8E);
				break;
			case 16 :
				lcd_cmd(0x8F);
				break;
		}break;
		case 2 :
		switch(crs2){
			case 1 :
				lcd_cmd(0xC0);
				break;
			case 2 :
				lcd_cmd(0xC1);
				break;
			case 3 :
				lcd_cmd(0xC2);
				break;
			case 4 :
				lcd_cmd(0xC3);
				break;
			case 5 :
				lcd_cmd(0xC4);
				break;
			case 6 :
				lcd_cmd(0xC5);
				break;
			case 7 :
				lcd_cmd(0xC6);
				break;
			case 8 :
				lcd_cmd(0xC7);
				break;
			case 9 :
				lcd_cmd(0xC8);
				break;
			case 10 :
				lcd_cmd(0xC9);
				break;
			case 11 :
				lcd_cmd(0xCA);
				break;
			case 12 :
				lcd_cmd(0xCB);
				break;
			case 13 :
				lcd_cmd(0xCC);
				break;
			case 14 :
				lcd_cmd(0xCD);
				break;
			case 15 :
				lcd_cmd(0xCE);
				break;
			case 16 :
				lcd_cmd(0xCF);
				break;
		}break;
		default :
			lcd_cmd(0x80);
			lcd_data('c');
			lcd_data('u');
			lcd_data('r');
			lcd_data('s');
			lcd_data('o');
			lcd_data('r');
			lcd_data(' ');
			lcd_data('i');
			lcd_data('n');
			lcd_data('v');
			lcd_data('a');
			lcd_data('l');
			lcd_data('i');
			lcd_data('d');
	}
}

void lcd_print(int curs1, int curs2, char* wrd){
	/*
	 *This function prints a statement at a particular point
	 *curs1 represents the vertical
	 *curs2 represents the horizontal
	 *It should be remembered that the curs1 cannot be greater
	 than 2 and the curs2 cannot be greater than 16.
	 *It is also important to note that this function only
	 accepts string, therefore convert other variables to
	 char before passing it
	 */
	
	lcd_curs(curs1, curs2);
	for(int i = 0; i < strlen(wrd); i++){
		lcd_data(wrd[i]);
	}
}

adc_read(char channel){
	unsigned int a, result;
	ADMUX = channel;
	ADCSRA = 0x80;
	ADCH = 0x00;
	ADCL = 0x00;
	ADCSRA |= (1 << 6);
	//wait till conversion is finished
	while((ADCSRA & 0X40) != 0){}
	a = ADCL;
	result = ADCH;
	result = result << 8;
	result = result | a;
	
	return result;
	
}

int main(void){
	//for lcd
	DDRD = 0xFF;
	DDRC = 0x30;
	
	
	//for alarm
	DDRB |= 0x0C;

	lcd_init();
	lcd_print(1, 1, "IDAMA GAS SENSOR");
	lcd_print(2, 9, "BY EKENE");
	_delay_ms(1000);
	lcd_print(2, 9, "        ");
	
	char count[7];
	int vGas1;
	int vGas2;
	int rvGas;
	lcd_print(1,1, "Set:");
	
	while (1){
		rvGas = adc_read(rvgas) * 4.88; //4.88 = (5000mV/1024), it is used for conversion in this case
		sprintf(count, "%d   ", rvGas);
		lcd_print(1,5, count);
		
		vGas1 = adc_read(mq5_1) * 4.88;
		sprintf(count, "I:%d   ", vGas1);
		lcd_print(2,1, count);
		
		vGas2 = adc_read(mq5_2) * 4.88;
		sprintf(count, "O:%d   ", vGas2);
		lcd_print(2,10, count);
		
		if((vGas1 > rvGas) || (vGas2 > rvGas)){
			lcd_print(1, 11, "DANGER");
			buzz_high();
			valve_high();
			_delay_ms(2000);
		}
		else{
			lcd_print(1, 11, " SAFE ");
			buzz_low();
			valve_low();
		}
	}
}
