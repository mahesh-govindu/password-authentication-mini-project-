#include<lpc21xx.h>
void reset_password(char *,char *,char*);
int main()
{
	uart0_init(9600);
	lcd_init();
	char temp[20];
	int i=0,c=0,found=1;
	char password[100]="mahesh";
	char phone[11]="7989229909";
	char key[15]="yaalimadad";
	while(1)
	{
		found=1;
	uart0_tx_string("enter password: \r\n");
	while(1)
	{
		 found=1;
	  temp[i]=uart0_rx();
		if(temp[i]==13)
		{ 
			temp[i]='\0';
			break;
		}
		 uart0_tx('*');
		 lcd_data(temp[i]);
      i++;
	}
	for(i=0;password[i];i++)
	{
	   if(password[i]!=temp[i])
		 { 
			 found=0;
			 break;
			 }
		 }
	
		 if(found==0)
		 {  c++;
			 if(c<3)
			 {
			 uart0_tx_string("invalid password \r\n");
			  uart0_tx_string("try again \r\n");
			 }
	       else
				 {
					 uart0_tx_string("reset password: \r\n");
					  
					  reset_password(phone,password,key);
				 }
			 }
		   
			 
	    else if(password[i]=='\0' && temp[i]=='\0')
			{
				uart0_tx_string("permission is granted  \r\n");
				break;
			}
		 
}

}

void reset_password(char *phone,char *password,char*key)
{
	char mobile[11],ch,code[100];
	int i=0,j=0,found1=1,found2=1;
	uart0_tx_string("enter phone number:");
	while(1)
	{
	ch=uart0_rx();
	uart0_tx(ch);
		if(ch==13)
			break;
		
	mobile[i]=ch;
		i++;
	}		
	mobile[i]='\0';
	i=0;
	uart0_tx_string("enter keyword: \r\n");
	while(1)
		{
			ch=uart0_rx();
			uart0_tx(ch);
		if(ch==13)
			break;
		code[i]=ch;
		i++;
		
		}
	code[i]='\0';
	
	for(i=0;phone[i];i++)
		{
			if(phone[i]!=mobile[i])
			{
				found1=0;
				break;
			}
		}
		for(j=0;code[j] || key[j];j++)
		{
			if(code[j]!=key[j])
			{
				found2=0;
				break;
			}
			
		}
		if(found1==0 || found2==0)
		{
			uart0_tx_string("invalid mobile or invalid key\r\n");
			uart0_tx_string("try after some time \r\n");
			return 0;
			
		}
	if((phone[i]=='\0' && mobile[i]=='\0') &&(key[j]=='\0' && code[j]=='\0'))
	{
		uart0_tx_string("enter new password:\r\n");
		i=0;
		while(1)
		{
			ch=uart0_rx();
		if(ch==13)
			break;
	    password[i]=ch;
      i++;			
			
		}
		password[i]='\0';
		uart0_tx_string("\r\npassword reset successfully\r\n");
	}
}
