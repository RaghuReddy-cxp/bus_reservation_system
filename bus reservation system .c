/* This project main scope to help the  Administrator who have N number of buses to maintain those buses is very complex but this project to help the administrator easy to handle all the travel buses */
/* Shortcut of this project : Which helps like how many buses are reserved and how many buses are ready to travel*/
#include<stdio.h>
#include<string.h>
#include<stdlib.h>


#define SEAT_CAPACITY 30 //macros define size or capacity  seats

  struct Passenger      //structure to initialize details
  {
      int busNo;
      int seatNo;
      char name[10];

  };

    void reserveSeat();
    void cancelReservation();               // function declarations
    void saveToFile(struct Passenger p);
    void loadReservations();
    void showReservations();
    void displayMenu();

    struct Passenger  Passengers[50];    //structure array to store the passengers details
    int count=0,i;


      void reserveSeat() //function definition to reserve seat
      {
           struct Passenger p;
          if(p.seatNo > SEAT_CAPACITY)
            printf("\n no available seat are there");
          printf("\n Enter the passenger details ");
          printf("\n Enter the bus no:");
          scanf("%d",&p.busNo);
          printf("\n enter seat no:");
          scanf("%d",&p.seatNo);
          printf("\n Enter your name :");
          fflush(stdin);
          gets(p.name);
           p.name[strcspn(p.name, "\n")] = '\0';
           // check the availability of seats

              for (int i = 0; i < count; i++) {
          if(Passengers[i].busNo == p.busNo && Passengers[i].seatNo == p.seatNo) {
            printf("Sorry! Seat %d on Bus %d is already reserved.\n", p.seatNo, p.busNo);
            return;

        }
    }

           Passengers[count++]=p;
              saveToFile(p);
              printf("\n bus no %d of seat %d  for %s is successfully reserved \n ",p.busNo,p.seatNo,p.name);

      }

    void cancelReservation() // function definition to cancel seat
    {
        int busNo,seatNo;
        printf("\n Enter bus No");
        scanf("%d",&busNo);
        printf("\n Enter seat no:");
        scanf("%d",&seatNo);
        int found=0;
        FILE *fp=fopen("busdata.txt","w");    //files to store the passenger data permanently
        for(i=0;i<count;i++)
        {
         if(Passengers[i].busNo==busNo && Passengers[i].seatNo==seatNo)
         {
            found=1;
             printf("\n the reservation is canceled for %s (busNo %d and seatNO %d) \n ",Passengers[i].name,Passengers[i].busNo,Passengers[i].seatNo);

            continue;
         }
             fprintf(fp,"%d %d %s",Passengers[i].busNo,Passengers[i].seatNo,Passengers[i].name);


        }

           fclose(fp);
           if(found)
            loadReservations();
           else
            printf("\n No matchings are found \n ");


    }

    void showReservations() // function to show all reservations
    {


        printf("======Current reservations=======");
        if(count==0)
        {
          printf("\n NO reservations yet");
            return;
        }

          for(i = 0;i < count; i++)
          {

              printf("\n Bus No %d ||  Name %s || Seat No %d \n \n ",Passengers[i].busNo,Passengers[i].name,Passengers[i].seatNo);

          }
    }

    void saveToFile(struct Passenger p) //function definition to save file permanantly
    {

        FILE *fp=fopen("busdata.txt","a");   // file to append the data
        if(fp==NULL)
        {
            printf("error occurs ");
            return;
        }
        fprintf(fp,"%d %d %s",p.busNo,p.seatNo,p.name);
        fclose(fp);
    }

    void loadReservations() // function definition to read the details using file handling functions
    {
        FILE*fp=fopen("busdata.txt", "r");  // file to read the data
        if(fp == NULL)
        {
            return;

        }
        count=0;
        while(fscanf(fp,"%d %d %[^\n ]",&Passengers[count].busNo,&Passengers[count].seatNo,&Passengers[count].name) == 3)
        {
            count++;

        }
        fclose(fp);

    }


     void  displayMenu() //menu display function definition
     {

           printf("======= Bus reservation System ========");
           printf("\n 1. Reserve a Seat\n");
           printf("2. Show All Reservations\n");
           printf("3. Cancel a Reservation\n");
           printf("4. Exit\n");
     }
     int main() //main function definition
     {

         char s1[10],s2[] = "RaghuReddy";
         int length=0,i,j;
         printf("\n enter the password to login :");
         gets(s1);
         i=0;
          while(s1[i]==s2[i] && s1[i]!='\0' && s2[i]!='\0')
            i++;
          if(s1[i]=='\0' && s2[i]=='\0')
         {
         int choice;
         loadReservations();
         while(1)
         {
             displayMenu();
             scanf("%d",&choice);
             switch(choice)
             {

                 case 1:reserveSeat();
                  break;
                  case 2:showReservations();
                  break;
                  case 3:cancelReservation();
                  break;
                  case 4:printf("Exiting... Thank you!\n");
                         exit(0);
                 default:printf("\n Invalid option! try again ");

             }
     }

      }
      else
        printf("password incorrect !");
     }
