#include<stdio.h>
#include<string.h>
#include<stdlib.h>
int withdrawl(int **pin,int);
int option(int *pin,int);
int deposite(int);
int change_pin(int **pin);
void check_balance(int **pin,int);
void home(int apin,char name[],char acn[]);
void data_write();
void data_read();
struct bank
{
	char name[50];
	char acn[16];
	int atpin;
};
int main()  //main funtion region
{
	
	int op;
	
	
	printf("Welcome to yOg bAnk\n\n");
	
	printf("\n1. create new account");
	printf("\n2. continue with previous account\n");
	printf("3.Exist\n");
	printf(" NOTE:-If you are new on this program, first go through 1 option\n");
	scanf("%d",&op);
	if(op==1)
	{
		data_write(); //In working.	
	}
	else if(op==2)
					//printf("\nThis option is under development\n");
	data_read();
	else if(op==3)
	return 0;
	else
	printf("!!!!Enter is Invalid \n");
					//data_read(); //this function is not prepared till
	printf("Thank you for banking with me\n");   
	return 0;
}
void data_read()//reading data from file
{
	char a;
	struct bank ac1;
	FILE *fp;
	fp=fopen("bankATM.txt","r");
	fscanf(fp,"%s %s %d",&ac1.name,&ac1.acn,&ac1.atpin);
	fclose(fp);
	printf("Name: %s\n",ac1.name);
	printf("A/C no: %s\n",ac1.acn);
	printf("Even your ATM pin is saved as previous\n");
	printf("Are you sure want to proceed further(y/n): \n");
	scanf("%c",&a);
	if(a=='y')
	home(ac1.atpin, ac1.name, ac1.acn);
	else if(a=='n')
	return;
	else 
	{
		printf("!!!!enter is invalid\n");
		return;
	}
}

void data_write() //writing new account in file memory
{
	struct bank ac1;
	int i,len,x;
	int length=0;
	FILE *fp;
	fp=fopen("bankATM.txt","w");
	if(fp==NULL)
	printf("file can not be opened");
	printf("Enter your lovely name: ");
	scanf("%s",&ac1.name);
	for(i=2;i>=1;i--)
	{
	
	printf("\nEnter 11-16 digit A/C no.: ");
	scanf("%s",&ac1.acn);
	len=strlen(ac1.acn);
	if(11>len||len>16)
	{
		printf("\n!!!!Invalid A/C no..\n");
		if(i==1)
		{
			printf("!!!!Ek dam fool ho kya ji\n");
			return;
		}
		else
	    printf("!!!!Jaisa kahte hain vaisa karo\n");
	   
	    printf("you have %d attempt left\n",i-1);
	    continue;
	
    }
    else
    break;
    }   
    for(i=2;i>=1;i--)
    {
	
	printf("Enter your atm pin: ");
	scanf("%d",&ac1.atpin);
	
	x=ac1.atpin;
	length=0;
	while(x>0)
	{
		x=x/10;
		length++;
	}
	if(length==4)
	{
		fprintf(fp,"%s %s %d",ac1.name,ac1.acn,ac1.atpin);
	    fclose(fp);
		home(ac1.atpin, ac1.name, ac1.acn);
		return;
	}
	else
	{
		if(i==1)
			printf("\n!!!! Ek dam se paagal ho kya ji\n");
		else
		printf("\n!!!!invalid ATM pin\n");
		printf("you have %d attempt left\n",(i-1));
	}	
	}	
}
void home(int apin,char name[],char acn[]) //home function
{
		int opt;
		int avb;
		avb=5000;
	
	printf("\nThank you for register in yOg bAnk\n");
	printf("You have given R.s 5000 for banking here\n\n");
	while(1)
	{
	avb=option(&apin,avb);
	printf("\n\nHello %s, A/C no. ending with **%s\n",name,acn+strlen(acn)-4);
	printf("----Available balance is R.s %d\n\n",avb);
	printf("1.Wish to continue banking\n");
	printf("2.Exit\n");
	scanf("%d",&opt);
	if(opt==1)
	continue;
	else
	return;
    }
}

int option(int *pin,int avb)
{
	
	char n;
	printf("\n1.Withdrawl\n");
	printf("2.Deposit\n");
	printf("3.Change pin\n");
	printf("4.Check balance\n");
	printf("5.back\n");
	printf("Enter any above option\n");
	scanf("%d",&n);
	switch(n)
	{
		case 1:
			{
			    avb= withdrawl(&pin,avb);
				
				break;
			}
		case 2:
			{
				avb= deposite(avb);
				break;
			}
		case 3:
			{
			    *pin=change_pin(&pin);
				break;
			}
		case 4:
			{
				check_balance(&pin,avb);
				break;
			}
		case 5:
			{
				main();
				break;
			}
			
	}
	return avb;
	
}
int withdrawl(int **pin,int avb)
{
	int am,rpin,opt,i,avlb;
	printf("Enter withdrawl amount: ");
	scanf("%d",&am);
	for(i=2;i>0;i--)
	{	
	printf("Enter ATM pin: ");
	scanf("%d",&rpin);
	if(rpin==**pin)
	{
	if((avb-20)<am&&am<=avb)
	{
	avlb=avb-am;
	printf("\n----Please collect your cash %d\n",am);	
	printf("\n!!!!Par atleast R.s 20 to rahne dete kanjush\n");
	return(avlb);	
	}
	else if(am<1)
	{
		printf("\n\n!!!!Invalid enter amount\n");
		return(avb);
	}
	else if(am>avb)
	{
		printf("\n\n!!!!Insufficient amount in your account\n");
		return(avb);
	}
	else
	{
	avlb=avb-am;
	printf("\n\n----Please collect your cash %d\n",am);
    return(avlb);
    }}
	else
	{
	printf("\n\n!!!!Incorrect pin\n");
	printf("%d attempt left/---\n",i-1);
    }
   }
   printf("\n\n!!!!Abe pin bhul gaye kya??\n");
   /*printf("1.exit 2.options\n");
   printf("want to:");
   scanf("%d"&opt);
   if(opt==1)*/
   return(avb);
}
int change_pin(int **pin)
{
	int rpin,npin,i;
	for(i=3;i>0;i--)
	{
	printf("Enter recent ATM pin: \n");
	scanf("%d",&rpin);
	if(**pin==rpin)
	{
		printf("Enter new ATM pin: ");
		scanf("%d",&npin);
		**pin=npin;
		printf("\n----ATM pin changed succesfully\n");
		return **pin;
		break;
	}
   else
   {
   	printf("\n!!!!incorrect pin\n");
    printf("%d attempt is left\n",i-1);
   }
 }
 printf("\n\nattempt exceed\n");
 printf("!!!!pin not changed, sorry\n");
 return **pin;	
}
int deposite(int avb)
{
    int am,i=1,opt,avlb;
  while(i=1)
  {
	am=0;
	printf("Enter cash to deposit: ");
	scanf("%d",&am);
	printf("you have enterded R.s %d cash\n",am);
	printf("1.deposit\n");
	printf("2.clear\n");
	printf("3.exit\n");
	printf("choose any of them:");
	scanf("%d",&opt);
	if(opt==1)
	{
		avlb=am+avb;
		printf("\n----Amount is credited in your account\n");
		return avlb;
		break;
	}
	else
	if(opt==3)
	{
		printf("!!!!deposited cancel\n");
		return avb;
		break;
	}
  }	
}
void check_balance(int **pin,int avb)
{
	int rpin,i;
	for(i=3;i>0;i--)
	{
	 printf("----Enter your 4 digit ATM pin: ");
	 scanf("%d",&rpin);
	 if(rpin==**pin)
	  {
		return;
		break;
	  }
   	 else
	  {
		printf("Incorrect pin\n");
	    printf("%d attempet left\n",i-1);
	  }
    }
    printf("\nsorry\n");
    return;
}
 
