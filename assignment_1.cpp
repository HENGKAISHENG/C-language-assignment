#include <stdio.h>
#include <stdlib.h>

const int ROWS = 6;
const int COLS = 30;

char seat[ROWS][COLS];
int seatID[ROWS][COLS];
int i,j;
char count;
char name[100],surname[100],nationality[100],year[5],month[3],day[3],email[100];
char gender;
int passportID,y,m,d; //y=year m=month d=day

//User information
void user_information(){
	printf("Enter your name:");
	scanf(" %[^\n]",&name);
	printf("Enter your surname:");
	scanf(" %[^\n]",&surname);
	printf("Enter your nationality:");
	scanf(" %[^\n]",&nationality);
	printf("Enter your passport ID:");
	scanf(" %d",&passportID);
	do{
		printf("Enter you gender (Male:M Female:F):");
		scanf(" %c",&gender);
		if(gender!='M'&&gender!='F'){
			printf("Invalid input! Enter again.\n");
		}
	}while(gender!='M'&&gender!='F');
	do{
		printf("Enter your date of birth (eg: YEAR MONTH DAY):");
		scanf(" %4s %2s %2s",&year,&month,&day);
		y=atoi(year);
		m=atoi(month);
		d=atoi(day);
		if(y<1925||y>2025||m<1||m>12||d<1||d>31){
			printf("Invalid input! Enter again.\n");
		}
	}while(y<1925||y>2025||m<1||m>12||d<1||d>31);
	printf("Enter your email adress:");
	scanf(" %s",&email);
}

//Ticket Generation
void ticket_generation(){
	printf("-------------------------------------------------------------------------------------------------------------------------------------\n");
	printf("Name: %s\n",name);
	printf("Surname: %s\n",surname);
	printf("Nationality: %s\n",nationality);
	printf("Passport ID: %d\n",passportID);
	printf("Gender (M:male F:female): %c\n",gender);
	printf("Date of birth: %d/%d/%d\n",y,m,d);
	printf("Email adress: %s\n",email);
	printf("Seat: ROW-%d COLUMN-%d\n",i,j);
	printf("Booking ID: %d\n",seatID[i][j]);
	printf("-------------------------------------------------------------------------------------------------------------------------------------\n");
}

//Initialized the seats to 'O'
void intseat(){
	for(i=0;i<6;i++){
		for(j=0;j<30;j++){
			seat[i][j]='O';
		}
	}
}

//Print the seat map
void printseat(){
//  show the serial number
	printf("   ");
	for(j=0;j<30;j++){
		printf("[%3d]",j);
	}
	
//	show the seats to user
	printf("\n");
	for(i=0;i<6;i++){
		printf("[%d]",i);
		for(j=0;j<30;j++){
			printf("[ %c ]",seat[i][j]);
		}
		printf("\n");
	}
}

//Reserve seat
void reserveseat(){
	//	prompt the user choose the seat
	do{
		user_information();
        printseat();
		printf("Please enter your place (row:0-5):");
		scanf(" %d",&i);
		printf("Please enter your place (column:0-29):");
		scanf(" %d",&j);
		
		if(i<0||i>5||j<0||j>29){
			printf("Invalid input. Please enter again.\n");
		}
		else if(seat[i][j]=='X'){
			printf("This seat is reserved!\n");
		}
		else{
			seat[i][j]='X';
			seatID[i][j]=7000000+(i*30+j);
			printf("Booking successful! This is your ticket:\n");
			ticket_generation();
			printf("Your seat map:\n");
			printseat();
		}
		
//		Validating user input
		do{
			printf("Continue with reservation? (y/n): ");
			scanf(" %c",&count);
			if(count!='y'&&count!='n'){
				printf("Invalid choice! Please enter y/n.\n");
			}
		}while(count!='y'&&count!='n');
		
	}while(count=='y');
}

//Cancel ticket
void cancelticket(){
	int id;
	
	do{
		printf("Enter your booking ID:");
		scanf(" %d",&id);
		
		if(id<7000000||id>7000000+(6*30+30)){
			printf("Invalid Booking ID. Try again.\n");
			continue;
		}
		
		i=(id-7000000)/30;
		j=(id-7000000)%30;
		
		if(seat[i][j]!='X'){
			printf("This seat is not reserved! Try again.\n");
			continue;
		}
		else{
			seat[i][j]='O';
			printf("Booking %d canceled successfully! (Row: %d, Column: %d)\n", id, i, j);
			printseat();
		}
		
		do{
			printf("Continue with cancellation? (y/n): ");
			scanf(" %c",&count);
			if(count!='y'&&count!='n'){
				printf("Invalid choice! Please enter y/n.\n");
			}
		}while(count!='y'&&count!='n');
	}while(count=='y');
	
}



int main() {
    int option;
    int action = 1;
    
    intseat();
    
    do {
        printf("What you want to choose?\n");
        printf("1.Reserve seats.\n");
        printf("2.Cancel ticket.\n");
        printf("3.Finish action.\n");
        printf("Your option: ");
        scanf("%d", &option);
        
        switch(option) {
            case 1:
                reserveseat();
                break;
            case 2:
                cancelticket();
                break;
            case 3:
                printf("Goodbye!\n");
                action = 0;
                break;
            default:
                printf("Invalid input! Enter again.\n");
                break;
        }
    } while (action==1);
    
    return 0;
}
