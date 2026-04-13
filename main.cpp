#include <iostream>
#include <fstream>
#include <vector>
#include <random>
#include <cmath>

using namespace std;
ofstream g("evolutie.txt");
int dimensiune_populatie,c1,c2,c3,precizie,nr_etape,i;
double a,b,length_calc,discretizare, fitness_total,u,pc,pm;
long long l;
struct Individ
{
    vector<bool> biti;
    double x;
    double fitness;
    double probabilitate_selectie;
    double probabilitate_cumulata;
};
int convertire_baza10(vector<bool> biti)
{
    int numar_baza10=0;
    for(int i=0;i<l;++i)
    {
        numar_baza10+=biti[i]*pow(2,l-1-i);
    }
    return numar_baza10;

}
void afisare_populatie(vector<Individ> &populatie)
{
    int j,i;
    for(i=0;i<dimensiune_populatie;++i)
    {
    g<<"Cromozom: ";
    for(j=0;j<l;++j)
    g<<populatie[i].biti[j];
    g<<' ';
    g<<"xi: "<<populatie[i].x<<' '<<"Fitness: "<<populatie[i].fitness;
    g<<endl;
    }
}
void probabilitati_selectie(vector<Individ> &populatie)
{
    fitness_total=0;
    for(int i=0;i<dimensiune_populatie;++i)
        fitness_total+=populatie[i].fitness;
     vector<double> sume_partiale_fitness(dimensiune_populatie);
    for(int i=0;i<dimensiune_populatie;++i)
    {
        for(int j=0;j<=i;++j)
        sume_partiale_fitness[i]+=populatie[j].fitness;
    }
        populatie[0].probabilitate_cumulata=0;
        populatie[0].probabilitate_selectie=populatie[0].fitness/fitness_total;
    for(int i=1;i<dimensiune_populatie;++i)
    {
        populatie[i].probabilitate_cumulata=sume_partiale_fitness[i]/fitness_total;
        populatie[i].probabilitate_selectie=populatie[i].fitness/fitness_total;
        //g<<"Cromozom "<<i<<" cu probabilitatea de selectie: "<<populatie[i].probabilitate_selectie<<endl;

    }
}
void probabilitati_selectie_initiale(vector<Individ>&populatie)
{
    g<<"Probabilitati selectie: "<<endl;
    fitness_total=0;
    for(int i=0;i<dimensiune_populatie;++i)
        fitness_total+=populatie[i].fitness;
     vector<double> sume_partiale_fitness(dimensiune_populatie);
    for(int i=0;i<dimensiune_populatie;++i)
    {
        for(int j=0;j<=i;++j)
        sume_partiale_fitness[i]+=populatie[j].fitness;
    }
       populatie[0].probabilitate_cumulata=0;
       populatie[0].probabilitate_selectie=populatie[0].fitness/fitness_total;
       g << "Cromozom 0 cu probabilitatea de selectie: " << populatie[0].probabilitate_selectie << endl;
    for(int i=1;i<dimensiune_populatie;++i)
    {
        populatie[i].probabilitate_cumulata=sume_partiale_fitness[i]/fitness_total;
        populatie[i].probabilitate_selectie=populatie[i].fitness/fitness_total;
        g<<"Cromozom "<<i<<" cu probabilitatea de selectie: "<<populatie[i].probabilitate_selectie<<endl;

    }
}
void intervale_probabilitati_selectie(vector<Individ> populatie)
{
    g<<"Intervale probabilitati selectie: "<<endl;
         for(int i=0;i<dimensiune_populatie;++i)
    {

        g<<populatie[i].probabilitate_cumulata<<endl;
    }

}
int maxim_fitness(vector<Individ> populatie)
{
    int ma=populatie[0].fitness,poz=0;
    for(int i=1;i<dimensiune_populatie;++i)
    {
        if(populatie[i].fitness>ma)
        {
            ma=populatie[i].fitness;
            poz=i;
        }
    }
    return poz;

}
double maxim_fitness2(vector<Individ> populatie)
{
    double ma=populatie[0].fitness,poz;
    for(int i=1;i<dimensiune_populatie;++i)
    {
        if(populatie[i].fitness>ma)
        {
            ma=populatie[i].fitness;

        }
    }
    return ma;

}
int cautare_binara(double u, vector<Individ> populatie)
{
    int i=0;
    int j=dimensiune_populatie-1;
    int mijloc;
    while(i<j)
    {
        mijloc = i + (j-i)/2;
        if(populatie[mijloc].probabilitate_cumulata>=u)
        {
            j=mijloc;

        }
        else
        {
            i=mijloc+1;
        }
    }
    return j;
}
void proces_selectie(vector<Individ> populatie, vector<Individ>&generatie_urmatoare,int e)
{
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<double>valoare_selectie_random(0.0,1.0);

    int indice_individ_elitist=maxim_fitness(populatie);
    generatie_urmatoare.push_back(populatie[indice_individ_elitist]);
    for(int i=1;i<dimensiune_populatie;++i)
    {

    double u = valoare_selectie_random(gen);
    int index_castigator = cautare_binara(u,populatie);
    if(e==0)
    g<<"u= "<<u<<" si selectam cromozomul "<<index_castigator<<endl;
    generatie_urmatoare.push_back(populatie[index_castigator]);
    }

}
void recombinare(vector<Individ>& populatie, int l, int e)
{
    vector<int> indexi_combinare;
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<double> valoare_selectie_random(0.0, 1.0);
    uniform_int_distribution<int> valoare_rupere_random(1, l - 1);
    for(int i = 1; i < dimensiune_populatie; ++i)
    {
        double u = valoare_selectie_random(gen);
        if(u < pc)
        {
            indexi_combinare.push_back(i);
        }
    }

    for(int i=0;i + 1< indexi_combinare.size(); i=i + 2)
    {
        int p1 = indexi_combinare[i];
        int p2 = indexi_combinare[i + 1];
        int ruptura = valoare_rupere_random(gen);
        if(e==0)
        {
            g << "Recombinare dintre cromozomul " << p1 << " si cromozomul " << p2 << ":" << endl;
            for(int j = 0; j < l; ++j) g << populatie[p1].biti[j];
            g << " ";
            for(int j = 0; j < l; ++j) g << populatie[p2].biti[j];
            g << " punct de ruptura: " << ruptura << endl;
        }
        for(int j=ruptura;j<l;++j)
        {
            bool temp = populatie[p1].biti[j];
            populatie[p1].biti[j] = populatie[p2].biti[j];
            populatie[p2].biti[j] = temp;
        }
        if(e == 0)
        {
            g << "Rezultat:" << endl;
            for(int j = 0; j < l; ++j) g << populatie[p1].biti[j];
            g << " ";
            for(int j = 0; j < l; ++j) g << populatie[p2].biti[j];
            g << "\n" << endl;
        }
    }
}
void mutatie(vector<Individ>&populatie,int  e,int l)
{
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<double> valoare_mutatie_random(0.0, 1.0);
    if(e == 0)
    {
        g << "Probabilitate de mutatie pentru fiecare gena " << pm << endl;
        g << "Au fost modificati cromozomii:" << endl;
    }
    for(int i=1;i<dimensiune_populatie;++i)
    {
        bool modificare=false;
        for(int j=0;j<l;++j)
        {

        double val_mutatie=valoare_mutatie_random(gen);
        if(val_mutatie<pm)
        {

            populatie[i].biti[j] = !populatie[i].biti[j];
            modificare=true;
        }
        }
        if(modificare==true &&e==0)
            g<<i<<endl;
    }

}
double calcul_fitness(double xi)
{
    return c1*xi*xi+c2*xi+c3;
}
vector<Individ> populatie;
vector<Individ> generatie_urmatoare;
int main()
{
    cout<<"Dimensiune populatie: "<<endl;
    cin>>dimensiune_populatie;
    cout<<"Capete intervale: "<<endl;
    cin>>a>>b;
    cout<<"Coficienti: "<<endl;
    cin>>c1>>c2>>c3;
    cout<<"Precizie: "<<endl;
    cin>>precizie;
    cout<<"Probabilitate combinare: "<<endl;
    cin>>pc;
    cout<<"Probabilitate mutatie: "<<endl;
    cin>>pm;
    cout<<"Numar etape: "<<endl;
    cin>>nr_etape;

    populatie.resize(dimensiune_populatie);
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<>bit_alocator(0,1);
    uniform_real_distribution<double>valoare_selectie_random(0.0,1.0);


    length_calc = log2((b - a) * pow(10, precizie));
    l = ceil(length_calc);
    discretizare = (b - a) / pow(2.0, l);
    for(int i=0;i<dimensiune_populatie;++i)
    {
         populatie[i].biti.resize(l);
         for(int j=0;j<l;++j)
        populatie[i].biti[j]=bit_alocator(gen);
    }

    for(int i=0;i<dimensiune_populatie;++i)
    {
      populatie[i].x=a+convertire_baza10(populatie[i].biti)*discretizare;
      populatie[i].fitness=calcul_fitness(populatie[i].x);
    }
    g<<"Populatie initiala: "<<endl;
    afisare_populatie(populatie);
    probabilitati_selectie_initiale(populatie);
    intervale_probabilitati_selectie(populatie);
    for(int e=0;e<nr_etape;++e)
    {
    generatie_urmatoare.clear();
    proces_selectie(populatie,generatie_urmatoare,e);
    populatie=generatie_urmatoare;

        for(int i = 0; i < dimensiune_populatie; ++i)
        {
            populatie[i].x = a + convertire_baza10(populatie[i].biti) * discretizare;
            populatie[i].fitness = calcul_fitness(populatie[i].x);
        }
            probabilitati_selectie(populatie);

            if(e==0)
            {
            g<<"Dupa selectie: "<<endl;
            afisare_populatie(populatie);
            }
         recombinare(populatie,l,e);
         for(int i = 0; i < dimensiune_populatie; ++i)
        {
            populatie[i].x = a + convertire_baza10(populatie[i].biti) * discretizare;
            populatie[i].fitness = calcul_fitness(populatie[i].x);
        }
            probabilitati_selectie(populatie);

            if(e==0)
            {
            g<<"Dupa recombinare: "<<endl;
            afisare_populatie(populatie);
            }
         mutatie(populatie, e,l);
          for(int i = 0; i < dimensiune_populatie; ++i)
        {
            populatie[i].x = a + convertire_baza10(populatie[i].biti) * discretizare;
            populatie[i].fitness = calcul_fitness(populatie[i].x);
        }
            probabilitati_selectie(populatie);

            if(e==0)
            {
            g<<"Dupa mutatie: "<<endl;
            afisare_populatie(populatie);
            }
        g<<"Evolutia maximului: "<<endl;
        g<<"Fitness maxim: "<<maxim_fitness2(populatie)<<endl;
        g<<"Medie fitness: "<<(double)fitness_total/dimensiune_populatie<<endl;
    }

    return 0;
}
