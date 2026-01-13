#include<stdio.h>
#include<stdlib.h>
int no_of_evoters=0;
typedef struct
{
    char name[25];
    char s;
    int votes;

}party;
typedef struct {
    int idno;
    char person[25];
    int hasvoted;
    int age;
}voters;


void partyRead()
{
    FILE* fp;
    char str[100];
    fp=fopen("candi.txt","r");
    while(fgets(str,100,fp))
    {
        printf("%s",str);
    }
}
voters getdet()
{
    voters v;
    FILE* fv;
    fv=fopen("voters.txt","a");
    printf("enter the idnos and name and age");
    scanf("%d",&v.idno);
    scanf("%s",v.person);
    scanf("%d",&v.age);
    if(v.age<18)
    {
        v.hasvoted=-1;
    }
    else
        v.hasvoted=0;
    fwrite(&v,sizeof(v),1,fv);
    return v;
    fclose(fv);
}
void castevote(int x,voters *v,int n,party *c,int num)
{
    char ch;
    for(int i=0;i<n;i++)
    {
        if(x==v[i].idno)
        {
            if(v[i].hasvoted==0 && v[i].hasvoted != -1)
            {
                printf("enter your party symbol");
                scanf(" %c",&ch);
                no_of_evoters+=1;
                for(int j=0;j<num;j++)
                {
                    if(ch==(c[j].s))
                    {
                        c[j].votes+=1;
                        v[i].hasvoted=1;
                    }
                }  
            }
            else
                printf("You are ineligible to vote or you already casted vote \n");
        }
    }
}
void result(party *c,int n)
{
    for(int i=0;i<n;i++)
    {
        printf("%s has got %d of votes\n",c[i].name,c[i].votes);
    }
}
int main()
{
    FILE* fp,*fptr;
    int n,no;
    party *c;
    voters *v;
    
    printf("Enter number of canditates to participate\n");
    scanf("%d",&n);

    c=(party*)malloc(sizeof(party)*n);

    fp=fopen("candi.txt","w");
    fptr=fopen("symbol.txt","w");
    if(fp==NULL && fptr==NULL)
    {
        return 0;
    }
    printf("\n\n---------Canditates selection process---------\n\n");
    for(int i=0;i<n;i++)
    {
        printf("Enter name and corresponding symbol for the party");
        scanf("%s %c",c[i].name,&c[i].s);
        fprintf(fp,"%d.Name : %s    symbol : %c\n",i+1,c[i].name,c[i].s);
        putc(c[i].s,fptr);
        c[i].votes=0;
    }
    fclose(fp);
    fclose(fptr);
    printf("\n\n----------Canditates participating in the election----------\n");
    partyRead();

    printf("\n-----voters details-------\n");
    printf("enter number of voters now\n");
    scanf("%d",&no);
    v=(voters*)malloc(sizeof(voters)*no);
    for(int i=0;i<no;i++)
    {
        v[i]=getdet();
    }
    printf("\n\n---------Election process------------\n\n");
    for(int j=0;j<no;j++)
    {
        int z=0;
        printf("enter your idno");
        scanf("%d",&z);
        castevote(z,v,no,c,n);
    }
    printf("\n\n-----------Results annoucement-----------------\n\n");
    {
        result(c,n);
    }




    return 0;
}