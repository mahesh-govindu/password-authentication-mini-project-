#include<lpc21xx.h>
#include<string.h>
#include"header.h"
void lcd_data(unsigned char data)
{
	unsigned int temp;
 IOCLR1=0XFE<<16;
 temp=(data & 0xF0)<<16;
	IOSET1=temp;
 IOSET1=1<<17;
 IOCLR1=1<<18;
 IOSET1=1<<19;
 delay_ms(2);
 IOCLR1=1<<19;
 
	
 IOCLR1=0XFE<<16;
	temp=(data & 0x0F)<<20;
	IOSET1=temp;
 IOSET1=1<<17;
 IOCLR1=1<<18;
 IOSET1=1<<19;
 delay_ms(2);
 IOCLR1=1<<19;
 }
 void lcd_cmd(unsigned char cmd)
{
	unsigned int temp;
 IOCLR1=0XFE<<16;
 temp=(cmd & 0xF0)<<16;
	IOSET1=temp;
 IOCLR1=1<<17;
 IOCLR1=1<<18;
 IOSET1=1<<19;
 delay_ms(2);
 IOCLR1=1<<19;
 
 
 IOCLR1=0XFE<<16;
 temp=(cmd & 0x0F)<<20;
	IOSET1=temp;
 IOCLR1=1<<17;
 IOCLR1=1<<18;
 IOSET1=1<<19;
 delay_ms(2);
 IOCLR1=1<<19;
 }
 void lcd_init()
 {
 IODIR1=0xFE<<16;
 PINSEL2|=0x0;
 lcd_cmd(0x02);//enable 4 bit mode
 lcd_cmd(0x28);// enable double line
 lcd_cmd(0x0e);//enable cursor
 
 
 }
void lcd_string(char *p)
{
while(*p)
{
lcd_data(*p);
p++;
}
}

void lcd_binary(int num)
{
	int pos;
	for(pos=7;pos>=0;pos--)
	{
		lcd_data((num>>pos&1)+48);
	}
}
	

void lcd_hexa(int num)
{
	int pos;
	int ch;
	for(pos=28;pos>=0;pos -=4)
	{
		ch=num>>pos & 0x0f;
		if(ch<10)
			lcd_data(ch+48);
		else
			lcd_data(ch-10+'A');
		
	}
}

void lcd_integer(int num) 
{ 
int a[10],i; 
if(num<0) 
{ lcd_data('-'); 
  num=-num; 
 }  
if(num==0)
  { 
	lcd_data('0');
	return;  
	} 
	for(i=0;num;num=num/10,i++)  
	a[i]=num%10+48; 
	for(i=i-1;i>=0;i--) 
lcd_data(a[i]);
} 
void lcd_float(float f)
 { 
 int num;
 if(f<0) 
 {  
 lcd_data('-'); 
 f=-f; 
 }  
 if(f==0) 
 { 
 lcd_string("0.0"); 
 return; 
 }
 num=f; 
 lcd_integer(num); 
 lcd_data('.'); 
 num=(f-num)*1000000;  
 lcd_integer(num);
 
 }

