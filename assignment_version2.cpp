#include <stdio.h>
#include <ctype.h>
#include <time.h>

const int ROWS = 6;
const int COLS = 30;

int get_current_year(){
	time_t t = time(NULL);
	struct tm tm = *localtime(&t);
	return tm.tm_year + 1900;
}

void print_current_date_time(){
	time_t t = time(NULL);
	struct tm tm = *localtime(&t);
	printf("Booking Time:%04d/%02d/%02d %02d:%02d:%02d\n",tm.tm_year+1900,tm.tm_mon+1,tm.tm_mday,tm.tm_hour,tm.tm_min,tm.tm_sec);
}

struct Passengers{
	char name[100];
	char surname[100];
	char nationality[100];
	char gender;
	char IC_numbers[100];
	int year,month,day;
	int row,col;
	int bookingID;
};

struct Passengers passengers[ROWS*COLS];
const struct Passengers Empty_Passenger = {0};

struct Category{
	int totalPassengers = 0;
	int adultCount = 0;
	int childrenCount = 0;
	float adultPrice = 2000;
	float childrenPrice = 1500;
	float totalPrice = 0;
};


struct Seats{
	char status; //'O'=empty 'X'=reserved
	struct Passengers passengers;
};

struct Seats seats[ROWS][COLS];

//Initialized the seats to 'O'
void initseats(){
	for(int i=0;i<ROWS;i++){
		for(int j=0;j<COLS;j++){
			seats[i][j].status='O';
		}
	}
}

//Print the seat map
void printseats(){
	//show the series number
	printf("   ");
	for(int j=0;j<COLS;j++){
		printf("[%3d]",j);
	}
	
	printf("\n");
	
	//show the map to user
	for(int i=0;i<ROWS;i++){
		printf("[%2d]",i);
		for(int j=0;j<COLS;j++){
			printf("[ %c ]",seats[i][j].status);
		}
		printf("\n");
	}
}

//Change the string to capital letter
void strToupper(char *s){
	for(int i=0;s[i]!='\0';i++){
		s[i] = toupper(s[i]);
	}
}

//Count passenger
void choose_passenger_count(struct Category *q){
	printf("Enter number of adults: ");
    scanf("%d",&q->adultCount);
    printf("Enter number of children: ");
    scanf("%d",&q->childrenCount);

    q->totalPassengers = q->adultCount + q->childrenCount;
    
    q->adultPrice *= q->adultCount;
    q->childrenPrice *= q->childrenPrice;
    q->totalPrice = q->adultPrice + q->childrenPrice;
}

//Enter passenger information_1
void get_passenger_information_1(struct Passengers *p){
	
	printf("Enter your name:");
	scanf(" %[^\n]",p->name);
	strToupper(p->name);
	printf("Enter your surname:");
	scanf(" %[^\n]",p->surname);
	strToupper(p->surname);
	printf("Enter your nationality:");
	scanf(" %[^\n]",p->nationality);
	strToupper(p->nationality);
	
	do{
		printf("Enter your gender (M/m:Male F/f:Female):");
		scanf(" %c",&p->gender);
		
		p->gender=toupper(p->gender);
		
		if(p->gender!='M'&&p->gender!='F'){
			printf("Invalid input! Enter again.\n");
		}
		
	}while(p->gender!='M'&&p->gender!='F');
	
	printf("Enter your IC_numbers:");
	scanf("%s",p->IC_numbers);
	
	int n = 1;
	do{
		printf("Enter your date of birth\n");
		
		printf("Year:");
		scanf("%d",&p->year);
		if(p->year<1925||p->year>get_current_year()){
			printf("Invalid input! Enter again.\n");
			continue;
		}

		printf("Month:");
		scanf("%d",&p->month);
		if(p->month<1||p->month>12){
			printf("Invalid input! Enter again.\n");
			continue;
		}
		int maxDay;
		switch(p->month){
			case 1:case 3:case 5:case 7:case 8:case 10:case 12:
				maxDay = 31;
				break;
			case 4:case 6:case 9:case 11:
				maxDay = 30;
				break;
			case 2:
				if((p->year % 400 == 0) || (p->year % 4 == 0 && p->year % 100 != 0)){
					maxDay = 29;
				}
				else{
					maxDay = 28;
				}
				break;
		}
		
		printf("Day:");
		scanf("%d",&p->day);
		if(p->day<1||p->day>maxDay){
			printf("Invalid input! Enter again.\n");
			continue;
		}
		
		n = 0;
		
		
	}while(n==1);
	
}


//Enter passenger information_2
void get_passenger_information_2(struct Category *q){
	choose_passenger_count();
	
	for(int i=0;i<adultCount;i++){
		printf("The adult %d\n",i+1);
		int age;
		do{
			get_passenger_information_1(&passengers[i]);
			age = get_current_year() - passengers[i].year;
			if(age<18){
				printf("Error: This passenger is under 18, cannot be adult!\n");
			}
		}while(age<18);
	}
	
	for(int i=0;i<q->childrenCount;i++){
		printf("The children %d\n",i+1);
		int age;
		do{
			get_passenger_information_1(&passengers[q->adultCount + i]);
			age = get_current_year() - passengers[q->adultCount+i].year;
			if(age>=18){
				printf("Error: This passenger is 18 or older, cannot be child!\n");
			}
		}while(age>=18);
		
	}
}

//reserve seat
void reserve_seat(){
	
	for(int p=0;p<totalPassengers;p++){
		int row,col;
		int count = 1;
		do{
			printf("Seat map:\n");
			printseats();
			printf("%s, choose your seat\n", passengers[p].name);
			printf("ROW(0-5):");
			scanf(" %d",&row);
			printf("COLUMN(0-29):");
        	scanf(" %d",&col);
        	
        	if(row<0 || row>=ROWS || col<0 || col>=COLS){
        		printf("Invalid input!\n");
			}
			else if(seats[row][col].status=='X'){
				printf("This seat is reserved!\n");
			}
			else{
				seats[row][col].status = 'X';
            	seats[row][col].passengers = passengers[p];
            	passengers[p].row = row;
            	passengers[p].col = col;
            	passengers[p].seatID = 7000000 + (row * COLS + col);
            	printf("Your seat map:\n");
            	printseats();
            	count = 0;
			}
		}while(count==1);   
	}
}


//print passenger information_1
void print_passenger_information_1(struct Passengers *p,struct Category *q){
	printf("Name:%s\n",p->name);
	printf("Surname:%s\n",p->surname);
	printf("Nationality:%s\n",p->nationality);
	printf("Gender:%c\n",p->gender);
	printf("IC number:%s\n",p->IC_numbers);
	printf("Your date of birth(YYYY/MM/DD):%04d/%02d/%02d\n",p->year,p->month,p->day);
	
	if((get_current_year()-p->year)>=18){
		printf("Category:Adult\n");
		printf("Your ticket price:%.2f\n",q->adultPrice);
	}
	else{
		printf("Category:Children\n");
		printf("Your ticket price:%.2f\n",q->childrenPrice);
	}
	
	printf("Your seat:\n");
	printf("ROW:%d COLUMN:%d\n",p->row,p->col);
	
	printf("Your Booking ID:%d\n",p->bookingID);
	
}

//print passenger information_2
void print_passenger_information_2(struct Category *q){
	for(int i=0;i<totalPassengers;i++){
		printf("--------------------------------------------------------------------------------------------------------------------------------\n");
		print_passenger_information_1(&passengers[i]);
		print_current_date_time();
		printf("--------------------------------------------------------------------------------------------------------------------------------\n");
	}
	printf("Total ticket price:%.2f\n",q->totalPrice);
}

//cancel seat
void cancel_seat(){
	int tem_id;
	int row,col;
	int count=1;
	
	do{
		printf("Enter your booking ID:");
		scanf(" %d",&tem_id);
		
		if(tem_id<7000000||tem_id>7000000+(5*COLS+29)){
			printf("Invalid Booking ID. Try again.\n");
			break;
		}
		
		row = (tem_id-7000000) / COLS;
		col = (tem_id-7000000) % COLS;
		
		if(seats[row][col].status!='X'){
			printf("This seat is not reserved! Try again.\n");
			break;
		}
		else{
			seats[row][col].status='O';
			seats[row][col].passengers = Empty_Passenger;
			printf("Booking %d canceled successfully! (Row: %d, Column: %d)\n", tem_id, row, col);
			printseats();
		}
		
		do{
			printf("Continue with cancellation? (1:yes/0:no): ");
			scanf(" %d",&count);
			if(count!=1 && count!=0){
				printf("Invalid choice! Please enter 1/0.\n");
			}
		}while(count!=1 && count!=0);
	}while(count==1);
		
	}
}
int main(){
	initseats();
	get_passenger_information_2();
	reserve_seat();
	print_passenger_information_2();
	
	return 0;
}