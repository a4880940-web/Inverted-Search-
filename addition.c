#include "apc.h"

int addition(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **headR,Dlist **tailR)
{
	/* Definition goes here */
	Dlist *temp1=*tail1;
	Dlist *temp2=*tail2;

	int sum,carry=0,digit;
	while(temp1!=NULL || temp2!=NULL)
	{
		int num1=0;
		int num2=0;

		if(temp1!=NULL)
		{
			num1=temp1->data;
			temp1=temp1->prev;
		}
		if( temp2!=NULL)
		{
			num2=temp2->data;

			temp2=temp2->prev;
		}
		sum=num1+num2+carry;
		digit=sum%10;
		carry=sum/10;

        insert_first(headR,tailR,digit);
		
	}
	if(carry)
	{
		insert_first(headR,tailR,carry);
	}	
	return SUCCESS;

}
