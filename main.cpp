#include <iostream>
#include <fstream>
#include <cstring>
#include <stdlib.h>
#include <conio.h>
#include <iomanip>
#include <windows.h>
#include <string>
using namespace std;

char nume_port[20][20],nume_portul[20],desen[20][20];
int adia[20][20]={0},n,m,durata;
struct port
{
    char port[21][21];
}nume;
void incarc_port()
{
    ifstream porturile("porturi");
    int portul,x,y,i;
    porturile>>n>>m;
    for(i=1;i<=m;i++)
    {
        porturile>>x>>y>>durata;
        adia[x][y]=durata;
        adia[y][x]=durata;
        //adia[0][x]=durata;
    }

}
void desen_harta()
{
    int i,j;
    for(i=1;i<=n;i++)
    {
        cout<<"  "<<i;
    }
    cout<<endl;
    for(i=1;i<=n;i++)
    {
        cout<<i<<" ";
        for(j=1;j<=n;j++)
        {
            if(adia[i][j]!=0)
            {
                adia[0][j]=i;
                cout<<adia[i][j]<<' ';
            }
            else
                cout<<"~ "<<' ';
        }
        cout<<endl;
    }
}
void incarca_port()
{
    ifstream portnume("vapoare");
    char s[20];
    int i;
    for(i=1;i<=n;i++)
    {
        portnume.getline(s,21);
        strcpy(nume_port[i],s);
        //cout<<"poz "<<i<<": "<<nume_port[i]<<endl;
       // portnume.getline();

    }
    //strcpy(nume_port[i],"BAU");

}

void lista_port()
{
    ifstream portnume("vapoare");
    char s[21];
    int i;
    cout<<"TOTAL:"<<n<<endl;
    for(i=1;i<=n;i++)
    {
        //portnume.getline(s,21);
        //portnume.get();
        cout<<i<<' '<<nume_port[i]<<endl;
    }
}
void afis_plecare()
{
    cout<<endl;
    cout<<"Curse existente: "<<endl;
    int i,j;
    for(i=1;i<=n;i++)
    {
        for(j=1;j<=n;j++)
        {
            if(adia[i][j]!=0)
            {
                cout<<nume_port[i]<<' ';
                cout<<"--->"<<nume_port[j]<<": "<<adia[i][j]<<" minute"<<endl;
            }
        }
    }
}
int sol[20],sol_final[20];
int port_sos;
int valid(int k)
{
    int i;
    for(i=1;i<k;i++)
       if(sol[i]==sol[k]) return 0;

    if(adia[sol[k-1]][sol[k]]==0)
        return 0;
    return 1;
}
int solutie(int k)
{
 if(sol[k]==port_sos)
    return 1;
 else return 0;
}

int suma(int k)
{
    int s=0;
    int i,j;
    for(i=1;i<k;i++)
    {
      s=adia[sol[i]][sol[i+1]]+s;
    }
    return s;

}
void afis_sol(int k)
{
    int sf=suma(k);
    for(int i=1;i<=k;i++)
    {
        cout<<nume_port[sol[i]]<<' ';
    }
    cout<<": "<<sf<<" minute"<<endl;
}
int sf,nrsol;
int minim=1000;
void back(int k)
{
    if(k>n)
        return;

    for(int i=1;i<=n;i++)
    {
        sol[k]=i;
        if(valid(k)!=0)
        {
            if(solutie(k)!=0)
            {
                sf=suma(k);
                afis_sol(k);//asa afisam toate cursele posibile
                nrsol++;
                if(sf<minim)
                {
                    minim=sf;
                    for(int j=1;j<=k;j++)
                    {
                        sol_final[j]=sol[j];
                    }
                    sol_final[k+1]=0;
                }
            }
            else
                back(k+1);

        }
    }
}

void plecari()
{
    system("CLS");
    cout<<endl;
    int tasta=5;
    //afis_plecare();
    //incarca_port();
    lista_port();
    while(tasta!=0)
    {
        system("CLS");
        lista_port();
        cout<<"** Calcularea drumului optim **"<<endl<<endl;
        cout<<"Introduceti portul din care vreti sa plecati:"<<endl;
        int port_plec;
        cin>>port_plec;
        cout<<"Introduceti port in care vreti sa ajungeti:"<<endl;
        cin>>port_sos;
        sol[1]=port_plec;
        minim=1000;
        cout<<"Rute posibile:"<<endl;
        back(2);
        if (minim<1000)
        {
            cout<<"*************************"<<endl;
            cout<<"Drum optim in "<<minim<<" minute:";
            cout<<nume_port[sol_final[1]];
            int i=2;
            while(sol_final[i]!=0)
            {
                cout<<"-->"<<nume_port[sol_final[i]];
                i++;
            }
            cout<<endl<<"*************************"<<endl;

        }
        else
        {
            cout<<"*************************"<<endl<<endl;
            cout<<"Nu exista traseu intre cele doua porturi!"<<endl;
            cout<<"*************************"<<endl<<endl;

        }
        cout<<"Apasati 0 pentru a iesi"<<endl;
        cout<<"Apasati 1 pentru a reintroduce";
        cin>>tasta;
    }
}
void sterg_port()
{
    int i,tasta,poz;
    system("CLS");
    for(i=1;i<=n;i++)
    {
        cout<<i<<" "<<nume_port[i]<<endl;
    }
    cout<<"Introduceti nr portul pe care doriti sa il stergeti";
    cin>>poz;
    for(int i = poz ; i <= n - 1; i ++)
        strcpy(nume_port[i],nume_port[i+1]);
    n --;
    lista_port();
    /*for(i=1;i<=n;i++)
    {
        if(a[4][i]!=0)
        {

        }
    }*/

}
void adaug_drum()
{
    int i,tasta,poz,j,ok[20][20]={0};
    ofstream f("porturi");
    int port1,port2,durata;
    system("CLS");
    for(i=1;i<=n;i++)
    {
        cout<<i<<" "<<nume_port[i]<<endl;
    }
    cout<<"Introduceti nr porturilor intre care doriti sa creati drum"<<endl;
    cin>>port1;
    cin>>port2;
    cout<<"Introduceti durata drumului:";
    cin>>durata;
    if(adia[port1][port2]!=0)
    {
        cout<<"DRUM DEJA EXISTENT";
        cout<<"Apasati 1 pentru a reintroduce";
        cin>>tasta;
        adaug_drum();
    }
    else
        adia[port1][port2]=durata;
    m++;
    f<<n<<' '<<m<<endl;
    for(i=1;i<=n;i++)
    {
        for(j=1;j<=n;j++)
        {
            if(adia[i][j]!=0 && ok[i][j]==0)
            {
               f<<i<<' '<<j<<' '<<adia[i][j]<<endl;
               ok[j][i]=1;
            }

        }
    }
    afis_plecare();
    cout<<nume_port[port1]<<" ---> "<<nume_port[port2]<<": "<<adia[port1][port2]<<" minute"<<endl;



}
void adaug_drum_nou()
{
    int i,tasta,poz,j,ok[20][20]={0};
    incarca_port();
    ofstream f("porturi");
    int port1,port2,durata;
    system("CLS");
    for(i=1;i<=n;i++)
    {
        cout<<i<<" "<<nume_port[i]<<endl;
    }
    cout<<"Introduceti nr portului cu care doriti sa creati drum cu  "<<nume_port[n]<<endl;
    cin>>port2;
    cout<<"Introduceti durata drumului:";
    cin>>durata;
    adia[n][port2]=durata;
    adia[port2][n]=durata;
    m++;
    f<<n<<' '<<m<<endl;
    for(i=1;i<=n;i++)
    {
        for(j=1;j<=n;j++)
        {
            if(adia[i][j]!=0 && ok[i][j]==0)
            {
               f<<i<<' '<<j<<' '<<adia[i][j]<<endl;
               ok[j][i]=1;
            }

        }
    }
    afis_plecare();
}
void adaug_port()
{
    int i,tasta,j,ok[20][21];
    char s[21];
    system("CLS");
    ofstream f("vapoare");
    ofstream g("porturi");
    cout<<"Introduceti numele noului port:   ";
    cin>>s;
    n++;
    g<<n<<' '<<m<<endl;
    for(i=1;i<=n;i++)
    {
        for(j=1;j<=n;j++)
        {
            if(adia[i][j]!=0 && ok[i][j]==0)
            {
               g<<i<<' '<<j<<' '<<adia[i][j]<<endl;
               ok[j][i]=1;
            }

        }
    }
    strcpy(nume_port[n],s);
    for(i=1;i<=n;i++)
    {
        f<<nume_port[i]<<endl;
    }
    adaug_drum_nou();
}
void administrator()
{
    system("CLS");
   cout<<"BINE ATI VENIT!"<<endl;
   int tasta=7;
    while(tasta!=0)
    {

        afis_plecare();
        cout<<"Apasati 2 pentru a modifica";
        cin>>tasta;
        if(tasta==2)
            system("CLS");
        cout<<"1. Stergere port"<<endl;
        cout<<"2. Adaug port"<<endl;
        cout<<"3. Adaugare drum"<<endl;
        cin>>tasta;
        switch(tasta)
        {
            case 1:
            sterg_port();
            _getch();
            break;

             case 2:
            adaug_port();
            _getch();
            break;

             case 3:
            adaug_drum();
            _getch();
            break;
        }
        cout<<"Apasati 0 pentru a iesi"<<endl;
        cout<<"Apasati 1 pentru a reintroduce";
        cin>>tasta;
         system("CLS");
    }
}
void admin()
{
    int tasta=7;
    char s[71]="";
    system("CLS");
    cout<<"INTRODUCETI PAROLA:"<<endl;
    cin>>s;
    if(strcmp(s,"ADMIN2024")==0)
    {
            administrator();
    }
    else
    {
        cout<<"PAROLA GRESITA"<<endl<<"apasati 1 pentru a reintroduce si 0 pentru a iesi";
        cin>>tasta;
        if(tasta==1)
        admin();

    }

}
void verif_croaziera()
{
    int tasta=6;
    while(tasta!=0)
    {
        system("CLS");
        int port_plecare,port2=5,port_init;
        lista_port();
        cout<<endl;
        desen_harta();
        cout<<endl;
        cout<<"Din ce port plecati?"<<endl;
        cin>>port_plecare;

        int drum_final[20]={0};
        drum_final[port_plecare]=1;
        port_init=port_plecare;
        int ok=0,timp=0;
        while(port2!=0)
        {
            cout<<"Prin ce port doriti sa treceti?"<<endl;
            if(ok==1)
            {
                cout<<"Apasati 0 pentru a termina"<<endl;
            }
            cin>>port2;
            ok=1;
            if(port2==0)
            {
                cout<<"CROAZIERA FINALA:"<<endl;
                break;
            }
            if(adia[port_plecare][port2]==0)
                cout<<"Croaziera indisponibila momentan"<<endl<<"DRUM IN LUCRU. . ."<<endl<<"Port de plecare: "<<nume_port[port_init]<<endl;
            else
            {
                timp=timp+adia[port_plecare][port2];
                port_plecare=port2;
                drum_final[port2]=port2;
            }
        }
        ok=0;
        if(adia[port_init][port_plecare]==0)
        {
            cout<<"Croaziera indisponibila momentan"<<endl;
            cout<<"Nu exista cale de intoarcere"<<endl;
            cout<<"Nu exista inca trecere intre "<<nume_port[port_init]<<" si "<<nume_port[port_plecare]<<endl;
            ok=1;
        }
        if(ok==0)
        {
            timp=timp+adia[port_plecare][port_init];
            cout<<nume_port[port_init];
            for(int i=1;i<=n && ok==0;i++)
            {
                if(drum_final[i]!=0 && i!=port_init)
                    cout<<" ---> "<<nume_port[i];
            }
            cout<<" ---> "<<nume_port[port_init]<<endl<<"Timp final: "<<timp<<endl;
            break;
        }
        cout<<"Apasati 0 pentru a parasi meniul"<<endl;
        cout<<"Apasati 1 pentru a reintroduce"<<endl;

        cin>>tasta;

        }
}
void verif_marfa()
{
   system("CLS");
    cout<<endl;
    int tasta=5;
    afis_plecare();
    lista_port();
    while(tasta!=0)
    {
        system("CLS");
        afis_plecare();
        cout<<"Calcularea drumului optim"<<endl<<endl;
        cout<<"Introduceti portul din care vreti sa plece vapoarele:"<<endl;
        int port_plec;
        cin>>port_plec;
        cout<<"Introduceti portul in care vreti sa ajunga marfa:"<<endl;
        cin>>port_sos;
        sol[1]=port_plec;
        cout<<"Rute posibile:"<<endl;
        back(2);
        if(nrsol<2)
        {
            cout<<"*************************"<<endl<<endl;
            cout<<"Nu exista traseu pentru a nu se ciocni!"<<endl;
            cout<<"*************************"<<endl<<endl;

        }
        cout<<"Apasati 0 pentru a iesi"<<endl;
        cout<<"Apasati 1 pentru a reintroduce";
        nrsol=0;
        cin>>tasta;
    }
}
void porturi_vizitate()
{
     system("CLS");
     int i,j,v[20]={0},max1=0,poz[20];
     for(i=1;i<=n;i++)
     {
         for(j=1;j<=n;j++)
         {
             if(adia[i][j]!=0)
             {
                 v[i]++;
                 if(v[i]>max1)
                 {
                     max1=v[i];
                     poz[i]=i;
                 }

             }
         }
     }
     //cout<<"Portul cel mai cautat:   "<<nume_port[poz];

     desen_harta();
    cout<<endl;

     cout<<"Porturile cele mai cautate:"<<endl<<endl;
     while(max1!=0)
     {
         for(i=1;i<=n;i++)
         {
             if(v[i]==max1)
                cout<<nume_port[i]<<" "<<v[i]<<endl<<endl;
         }
         max1--;
     }
}
void informatii()
{
    int tasta=5;
    while(tasta!=0)
    {
        system("CLS");
        int i,j,v[20]={0};
        for(i=1;i<=n;i++)
          {
           for(j=1;j<=n;j++)
            {
             if(adia[i][j]!=0)
             {
                 v[i]++;
             }
            }
          }
        for( int x=1;x<=n;x++)
        {
            cout<<x<<' '<<nume_port[x]<<endl;
        }
        cout<<"Introduceti nr portului de la care doriti informatii:"<<endl;
        cout<<"0.IESIRE"<<endl;
        cin>>tasta;
        switch(tasta)
        {
          case 1:
              cout<<"Plonia infiintat in 1990 ~ tara: Italia"<<endl;
              if(v[1]!=1)
                cout<<"Acest port este legat de "<<v[1]<<" porturi."<<endl;
                else cout<<"Acest port este legat de "<<v[1]<<" port."<<endl;
              cout<<"Legaturi: ";
                 for(int l=1;l<=n;l++)
                  {
                   if(adia[1][l]!=0)
                     {
                      cout<<endl<<nume_port[l];
                     }
                  }
            _getch();
            break;

          case 2:
              cout<<"Constanta infiintat in 1874 ~ tara: Romania"<<endl;
             if(v[2]!=1)
                cout<<"Acest port este legat de "<<v[2]<<" porturi."<<endl;
                else cout<<"Acest port este legat de "<<v[2]<<" port."<<endl;
             cout<<"Legaturi: ";
                 for(int l=1;l<=n;l++)
                  {
                   if(adia[2][l]!=0)
                     {
                      cout<<endl<<nume_port[l];
                     }
                  }
            _getch();
            break;

          case 3:
              cout<<"Maangalia infiintat in 1865 ~ tara: Romania"<<endl;
             if(v[3]!=1)
                cout<<"Acest port este legat de "<<v[3]<<" porturi."<<endl;
                else cout<<"Acest port este legat de "<<v[3]<<" port."<<endl;
             cout<<"Legaturi: ";
                 for(int l=1;l<=n;l++)
                  {
                   if(adia[3][l]!=0)
                     {
                      cout<<endl<<nume_port[l];
                     }
                  }
            _getch();
            break;

          case 4:
              cout<<"Amstelo infiintat in 1950 ~ tara: Viena"<<endl;
              if(v[4]!=1)
                cout<<"Acest port este legat de "<<v[4]<<" porturi."<<endl;
                else cout<<"Acest port este legat de "<<v[4]<<" port."<<endl;
              cout<<"Legaturi: ";
                 for(int l=1;l<=n;l++)
                  {
                   if(adia[4][l]!=0)
                     {
                      cout<<endl<<nume_port[l];
                     }
                  }
            _getch();
            break;

            case 5:
              cout<<"Copenyo infiintat in 1932 ~ tara: Danemarca"<<endl;
             if(v[5]!=1)
                cout<<"Acest port este legat de "<<v[5]<<" porturi."<<endl;
                else cout<<"Acest port este legat de "<<v[5]<<" port."<<endl;
             cout<<"Legaturi: ";
                 for(int l=1;l<=n;l++)
                  {
                   if(adia[5][l]!=0)
                     {
                      cout<<endl<<nume_port[l];
                     }
                  }
            _getch();
            break;

            case 6:
              cout<<"Informalo infiintat in 2000 ~ tara: Wales"<<endl;
             if(v[6]!=1)
                cout<<"Acest port este legat de "<<v[6]<<" porturi."<<endl;
                else cout<<"Acest port este legat de "<<v[6]<<" port."<<endl;
             cout<<"Legaturi: ";
                 for(int l=1;l<=n;l++)
                  {
                   if(adia[6][l]!=0)
                     {
                      cout<<endl<<nume_port[l];
                     }
                  }
            _getch();
            break;

            case 7:
              cout<<"Quatiol infiintat in 1974 ~ tara: Bulgaria"<<endl;
              if(v[7]!=1)
                cout<<"Acest port este legat de "<<v[7]<<" porturi."<<endl;
                else cout<<"Acest port este legat de "<<v[7]<<" port."<<endl;
              cout<<"Legaturi: ";
                 for(int l=1;l<=n;l++)
                  {
                   if(adia[7][l]!=0)
                     {
                      cout<<endl<<nume_port[l];
                     }
                  }
            _getch();
            break;

            case 8:
              cout<<"Rolle infiintat in 1990 ~ tara: Franta"<<endl;
              if(v[8]!=1)
                cout<<"Acest port este legat de "<<v[8]<<" porturi."<<endl;
                else cout<<"Acest port este legat de "<<v[8]<<" port."<<endl;
              cout<<"Legaturi: ";
                 for(int l=1;l<=n;l++)
                  {
                   if(adia[8][l]!=0)
                     {
                      cout<<endl<<nume_port[l];
                     }
                  }
            _getch();
            break;

            case 9:
              cout<<"L'Hospa infiintat in 1990 ~ tara: Spania"<<endl;
              if(v[9]!=1)
                cout<<"Acest port este legat de "<<v[9]<<" porturi."<<endl;
                else cout<<"Acest port este legat de "<<v[9]<<" port."<<endl;
              cout<<"Legaturi: ";
                 for(int l=1;l<=n;l++)
                  {
                   if(adia[9][l]!=0)
                     {
                      cout<<endl<<nume_port[l];
                     }
                  }
            _getch();
            break;

            case 10:
              cout<<"Wolle infiintat in 1998 ~ tara: Germania"<<endl;
              if(v[10]!=1)
                cout<<"Acest port este legat de "<<v[10]<<" porturi."<<endl;
                else cout<<"Acest port este legat de "<<v[10]<<" port."<<endl;
              cout<<"Legaturi: ";
                 for(int l=1;l<=n;l++)
                  {
                   if(adia[10][l]!=0)
                     {
                      cout<<endl<<nume_port[l];
                     }
                  }
            _getch();
            break;

        }
    }

}
void meniu()
{
    system("COLOR B0");
    string border= "*********************";
    int tasta=5;
    int terminal=80;
    while(tasta!=0)
    {
        system("CLS");
        system("COLOR B0");
        incarc_port();
        incarca_port();
        desen_harta();
        lista_port();
        cout<<endl;
        cout<<border<<endl;
        cout<<"*    ** MENIU **    *"<<endl;
        cout<< border <<endl <<endl;
        cout<<"  1. PLECARI" <<endl;
        cout<<"  2. CROAZIERA" <<endl;
        cout<<"  3. INFORMATII"<<endl;
        cout<<"  4. CELE MAI VIZITATE"<<endl;
        cout<<"  5. TRANSPORT MARFA"<<endl;
        cout<<"  6. ADMINISTRARE"<<endl;
        cout<<"  0. IESIRE"<<endl;
        cout<<border<<endl;
        cin>>tasta;
        switch(tasta)
        {
            case 1:
            plecari();
            _getch();
            break;

             case 2:
            verif_croaziera();
            _getch();
            break;

             case 3:
            informatii();
            _getch();
            break;

             case 4:
            porturi_vizitate();
            _getch();
            break;

             case 5:
            verif_marfa();
            _getch();
            break;

            case 6:
            admin();
            _getch();
            break;
        }
    }
}


int main()
{
    system("COLOR B0");

    FILE *file = fopen("logo.txt", "r");
    if (file == NULL) {
        perror("Nu s-a putut deschide fișierul logo.txt");
        return 1;
    }
    system("COLOR B0");
    char ch;
    while ((ch = fgetc(file)) != EOF) {
        putchar(ch);
    }

    fclose(file);
    getchar();
    system("CLS");

    meniu();
    return 0;
}
