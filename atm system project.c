#include <stdio.h>
#include<stdlib.h>
#include<string.h>
#include<conio.h>

  struct Account
  {
      int accno,pin;
      char name[30];
      float bal;
   };
   void creat_account_file()
   {
       struct Account a;
       FILE *fp;
       system("cls");
       fp=fopen("accounts.dat","ab+");
       printf("\t\t======CREAT ACCOUNT========\n\n");
       if(fp==NULL)
       {
           printf("\t\tError creating file.\n");
           return;
       }
       printf("\t\t Enter The Account Number :\n");
       scanf(" %d",&a.accno);
       printf("\t\t Enter The PIN            :\n");
       scanf(" %d",&a.pin);
       printf("\t\t Enter the Name           :\n");
       while(getchar()!='\n');
       fgets(a.name,sizeof(a.name),stdin);
       a.name[strcspn(a.name,"\n")]='\0';//remove new line
       printf("\n\t\t Enter Initial Balance     :\n");
       scanf("%f" ,&a.bal);
       if(a.bal<0)
       {
           printf("\n\t\t Invalid Balance.\n");
           fclose(fp);
           return;
       }


       fwrite(&a,sizeof(a),1,fp);
         fclose(fp);
       printf("\t\t== ACCOUNT CREATED SUCCESSFULLY==\n");

       printf("\t\t Press Any Key TO Return To The Main Menu....\n");
       getch();
       getch();
       }
       int login(struct Account *user)
       {
           struct Account a;
           int accno,pin;
           FILE *fp;
           system("cls");
           printf("\n\t\t ....LOGIN....\n");
           printf("\n\t\t Enter Account Number :\n");
           scanf("%d",&accno);
           printf("\n\t\t Enter Pin            :\n");
           scanf("%d",&pin);
           fp=fopen("accounts.dat","rb+");
           if(fp==NULL)
           {
               printf("\n\t\t No Accounts Found\n");
               getch();
               return 0;

           }
           while(fread(&a,sizeof(a),1,fp))
           {
               if(a.accno==accno&& a.pin==pin)
               {
                   *user=a;
                   fclose(fp);
                   return 1;
               }
           }
           fclose(fp);
           printf("\n\t\t Invalid Account Details....\n");
           printf("Pess Any Key To Return....\n");
           getch();
           return 0;
        }
        //update account after deposit/withdraw
        void update_acc( struct Account user)
        {
            struct Account a;
            FILE *fp;
            fp=fopen("accounts.dat","rb+");
            while(fread(&a,sizeof(a),1,fp))
            {
                if(a.accno==user.accno)
                {
                    fseek(fp,-sizeof(a),SEEK_CUR);
                    fwrite(&user,sizeof(user),1,fp);
                    break;
                }
            }
            fclose(fp);
        }
        //ATM menu
        void atm_menu( struct Account *user)
        {
            int choice;
            float amount;

                do
                {
                    system("cls");
                    printf("\n\t\t ========== WELCOME TO YOUR ATM ==============\n");
                    printf("\n\t\t Hello , %s\n",(*user).name);
                    printf("\t\t Account Number :%d\n",(*user).accno);
                    printf("\t\t Current Balance :%.2f\n",(*user).bal);
                    printf("\n\t\t 1. Check Balance\n");
                    printf("\n\t\t 2. Deposit Money\n");
                    printf("\n\t\t 3. Withdraw Money\n");
                    printf("\n\t\t 4. Logout\n");
                    printf("\n\t\t Enter Your Choice :\n");
                    scanf("%d",&choice);
                    switch(choice)
                    {
                    case 1:
                        printf("\n\t\t Your Current Balane Is :%.2f\n",(*user).bal);
                        break;
                    case 2:
                        printf("\n\t\t Enter The Amount To Deposit :\n");
                        scanf("%f",&amount);
                        if(amount<=0)
                            printf("\n\t\t Invalid Amount\n");
                        else{
                        (*user).bal+=amount;
                        update_acc(*user);
                        printf("\n\t\t Depost Successfully..\n");
                        }
                        break;
                    case 3:
                        printf("\n\t\t Enter The Amount To Withdraw :");
                        scanf("%f",&amount);
                        if(amount>(*user).bal)
                        {
                            printf("\n\t\t Insufficient Balance.\n");
                        }
                        else
                        {
                           (*user).bal -=amount;
                           update_acc(*user);
                           printf("\n\t\t PLEASE COLLECT YOUR CASH..\n");
                        }
                        break;
                    case 4:
                        printf("\n\t\t Logging Out...\n");
                        break;
                    default:
                        printf("\n\t\t Invalid Choice....\n");

                    }
                    if(choice!=4)
                    {
                        printf("\n\t\t Press Any Key Continue..\n");
                        getch();
                    }

                    }
                    while(choice!=4);
                }
int main()
{
    struct Account current_user;
    int ch;
    system("color 0B");
    do
    {
        system("cls");
        printf("\n\n\t\t========= REALISTIC ATM SYSTEM==========\n");
        printf("\t\t            1 . Creat Account\n");
        printf("\t\t            2 . Login\n");
        printf("\t\t            3 . Exit\n");
        printf("\t\     =========================================\n");
        printf("\n\t\t Enter Your Choice :\n");
        scanf("%d",&ch);
        switch(ch)
        {
        case 1:
            creat_account_file();
            break;
        case 2:
            if(login(&current_user))
            atm_menu(&current_user);
            break;

        case 3:
            printf("\n\t\t Exiting Thanku !!\n");
            break;
        default:
            printf("\n\t\t Invalid Choice \n");
            printf("\n\t\t Press Any Key To Continue...\n");
            getch();

        }



        }while(ch!=3);

    return 0;
}
