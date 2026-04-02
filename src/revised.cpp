#include <iostream>
#include<fstream>
using namespace std;
#include <math.h>
#include <cstdlib>
#define MAX(a,b) (((a)>(b))?(a):(b))
double peri=1.2,p=5/12,bar=5/12,smax=1.0;
void  migoperator(int np1,int np2,double (&pos)[500][500],double (&pos1)[500][500],int n)
{
	int i,j;
	int r1,r2;
	double r;
	for(i=0;i<np1;i++)
	{
	for(j=0;j<n;j++)
	{
		r=(rand()%2)*peri;
		if(r<=p)
		{
		r1=(rand()%np1);
		pos1[i][j]=pos[r1][j];
		}
	    else
		{
    	r2=(rand()%np2)+np1;
		pos1[i][j]=pos[r2][j];
		}

	}
	}
}


void butadj(int np1,int np2,double (&pos)[500][500],double (&pos1)[500][500],int n,int index[],int maxgen)
{
	int i,j,x;int x1;
	int r3;
	x=rand()%2;
	for(i=0;i<np2;i++)
	{
	for(j=0;j<n;j++)
	{
	if(x<=p)
	{
	pos1[i+np1][j]=pos[index[0]][j];
	}
	else
	{
	r3=(rand()%np2)+np1;
	pos1[i+np1][j]=pos[r3][j];
	if(x>bar)
	{
		x1=pos1[i+np1][j]+rand()%2;
	pos1[i+np1][j]=(x1)%2;
	}
	}
	}
	}
}



void fitness(double w[],double v[],int n,int c,int pop,double (&pos)[500][500],double f[])

{
	int i,j;
	double we,d,z;
	double L; L=10000;
	for(i=0;i<pop;i++)
	{
	d=0;we=0;
	for(j=0;j<n;j++)
	  {
	        we=we+w[j]*pos[i][j]; //
	   }

	for(j=0;j<n;j++)
	{
	   d=d+v[j]*pos[i][j];
	   z=MAX(0,(we-c));
	   f[i]=d-(L*z); //fitness function
	}

     }
}




void sort(double f[],double (&pos)[500][500],double (&pos1)[500][500],int n,int pop,int index[])
{
	int i,j,t1; double temp;
	t1=0;

	 for(i=0;i<pop;i++)
	    {

	       	index[i]=i;
	     }
	for(i=0;i<pop-1;i++)
	{
	for(j=i+1;j<pop;j++)
	{
                if(f[i]<f[j])
				{
                  temp=f[i];
                  f[i]=f[j];
				  f[j]=temp;
				  t1=index[i];
                  index[i]=index[j];
                  index[j]=t1;
              	}
	}
	}

	for(i=0;i<pop;i++)
	{
	for(j=0;j<n;j++)
 	{
	pos1[i][j]=pos[index[i]][j];
	cout<<pos1[i][j];
	}
	cout<<",";//<<"-"<<f[i]<<"-"<<",";
	}
}



void frac(double w[],double v[],double h[],int id[],int n)
{   int temp,i,j;
	temp=0;double temp1=0;
    for(i=0;i<n;i++)
	{
	h[i]=v[i]/w[i];
    }
    for(i=0;i<n;i++)
    	{
    	     cout<<h[i]<<",";
        }cout<<endl;

    for(i=0;i<n;i++)
    {
    	id[i]=i;
	}
	for(i=0;i<n-1;i++)
    {
    for(j=i;j<n;j++)
         {
        if(h[i]<h[j])
         {
     	temp=id[i];
     	temp1=h[i];
        id[i]=id[j];
        h[i]=h[j];
    	id[j]=temp;
    	h[j]=temp1;
    	   cout<<"swap"<<id[i]<<"and"<<id[j];
		 }
        }
   }cout<<"correct order of v/w here";
	for(i=0;i<n;i++)
   {
   	   cout<<i<<"-"<<id[i]<<"-"<<h[i]<<",";
	}
}


void goa(double (&pos1)[500][500],double w[],double v[],int c,double h[],int n,int pop,int id[],double f[])
{
	double wt=0;double temp=0,val=0;

	int i,j;

	for(i=0;i<pop;i++)
	{
	wt=0;val=0;temp=0;
	for(j=0;j<n;j++)
	{
		wt=wt+(pos1[i][j]*w[j]);
	}

	if(wt>c)
	{
		for(j=0;j<n;j++)
		{
		temp=temp+(pos1[i][id[j]]*w[id[j]]);
	    	if(temp>c)
	    	{
	    	temp=temp-(pos1[i][id[j]]*w[id[j]]);
	    	pos1[i][id[j]]=0;
	    	}
        }
			wt=temp;
	}

         for(j=0;j<n;j++)
         {
         	if(pos1[i][id[j]]==0 && (wt+w[id[j]])<=c)
         	{
         	pos1[i][id[j]]=1;
         	wt=wt+w[id[j]];
	        }
	     }
	 for(j=0;j<n;j++)
	 {
	 	val=val+(pos1[i][id[j]]*v[j]);

	 }f[i]=val;cout<<endl<<"*"<<f[i]<<",";
}}



void imp(double (&pos1)[500][500],double w[],double v[],int c,double h[],int n,int pop,int id[],double f[])
{
	int i,r,j,p;double temp=0,wt,val=0;double post[500][500];
	       for(i=0;i<pop;i++)
	       {
	          for(j=0;j<n;j++)
			 	{
			 		post[i][j]=pos1[i][j];
				 }
	       }
	for(i=0;i<pop;i++)
	{
		val=0;wt=0;temp=0;
		for(j=0;j<n;j++)
  		{
	     	wt=wt+(pos1[i][j]*w[j]);
		}
		for(j=0;j<n;j++)
		  		{
			     	val=val+(pos1[i][j]*v[j]);
				}
		temp=val;
		r=1;j=n-1;
		while(r!=0&&j>=0)
		{
		  if(pos1[i][id[j]]==1)
		   {
			p=id[j];
			r=0;
             cout<<"e";
		   }cout<<"j";
		   j--;
		}
		 wt=wt-w[p];cout<<"g";
		 val=val-v[p];
		 pos1[i][p]=0;
		 for(j=0;j<n;j++)
		 {
		 	if(pos1[i][id[j]]==0)
		 	{
		 		wt=wt+w[id[j]];
		 		val=val+v[id[j]];

			 if(wt<=c)
			 {
			 	pos1[i][id[j]]=1;
			 }
			 else
			 {
			 	wt=wt-w[id[j]];
			 	val=val-v[id[j]];
			 	pos1[i][id[j]]=0;
			 }
		    }
		 }
		 if(temp>val)
		 {
		 	for(j=0;j<n;j++)
		 	{
		 		pos1[i][j]=post[i][j];
			 }
		 }
	}
}



void mutl(double (&pos1)[500][500],double w[],double v[],int c,int n,int pop)
		{

    int i,j;double wt,temp1,temp,val,post[500][500];
	for(i=0;i<pop;i++)
	{
		for(j=0;j<n;j++)
		{
			post[i][j]=pos1[i][j];
		}
	}
	for(i=0;i<n;i++)
	{
	for(j=0;j<n;j++)
	 {
		 wt=wt+(pos1[i][j]*w[j]);
	}
	for(j=0;j<n;j++)
		 {
			 val=val+(pos1[i][j]*v[j]);
		}
	int x1,x2,x3,x4;
	x1=rand()%n;
	x2=rand()%n;
	temp=pos1[i][x1];
	pos1[i][x1]=pos1[i][x2];
	pos1[i][x2]=temp;
	for(j=0;j<n;j++)
	 {
	    temp=temp+(pos1[i][j]*w[j]);
	}
	for(j=0;j<n;j++)
		 {
		    temp1=temp1+(pos1[i][j]*v[j]);
		}
	   if(temp1<val||wt>c)
	   {
		   pos1[i][j]=post[i][j];
	   }

}
}


void enhance(double (&pos1)[500][500],double w[],double v[],int c,int n,int pop,int id[])
{
	int i,j;double val=0,wt;
	for(j=0;j<pop;j++){
		wt=0;val=0;
	for(i=0;i<n;i++)
	{
		wt=wt+(w[i]*pos1[j][i]);
	}
	for(i=0;i<n;i++)
		{
			val=val+v[i]*pos1[j][i];
		}

	for(i=0;i<n;i++)
	{
		if(pos1[j][id[i]]==0)
		{
			wt=wt+w[id[i]];
			if(wt<=c)
			{
				pos1[j][id[i]]=1;
				val=val+v[id[i]];
			}
			else
			{
				wt=wt-w[id[i]];
			}
		}
	}}
}




void enhance1(double (&pos1)[500][500],double w[],double v[],int c,int n,int pop,int id[],double h[])
{
	int i,j,k,t;double val=0,temp2,temp1;double post[500][500],wt=0;



		for(i=0;i<pop;i++)
			{
			for(k=0;k<n;k++)
				{
					post[i][k]=pos1[i][k];
				}}
    cout<<endl<<"here is the order";
		for(k=0;k<n;k++)
			{
				cout<<k<<"-"<<id[k]<<"-"<<h[id[k]]<<",";
			}cout<<endl;

	for(t=0;t<pop;t++){
		wt=0;val=0;
		for(i=0;i<n;i++)
			{
				wt=wt+pos1[t][i]*w[i];
			}temp1=wt;
			for(i=0;i<n;i++)
					{
						val=val+pos1[t][i]*v[i];
					}temp2=val; cout<<val<<"*before";

	for(i=0;i<n;i++)
	{

		if(pos1[t][i]==1)
		{
			pos1[t][i]=0;
			temp1=temp1-w[i];
			temp2=temp2-v[i];

			for(j=0;j<n;j++)
			{
			if(pos1[t][id[j]]==0&&id[j]!=i)
			{cout<< "entering yamini"<<endl;
				pos1[t][id[j]]=1;
				temp1=temp1+w[id[j]];
				if(temp1<=c)
				{
					temp2=temp2+v[id[j]];
					cout<<"entered";
				}
				else
				{
					temp1=temp1-w[id[j]];
					pos1[t][id[j]]=0;

				}
             //j++;
			}}
			if(temp2<=val)
			{
				for(i=0;i<n;i++)
				{
					pos1[t][i]=post[t][i];
				}
			}
			else
			{
			 for(i=0;i<n;i++)
				{
					post[t][i]=pos1[t][i];
				}
			 val=temp2;cout<<"*after----"<<val<<endl;
			 wt=temp1;
			}


		}


	}
	}

}


void enhance2(double (&pos1)[500][500],double w[],double v[],int c,int n,int pop,int id[],double (&posl)[10][500],double vtr)
{
	int i,j,k,wt=0;double val=0,temp2,temp1;double post[500][500],vlar;

		for(i=0;i<n;i++)
		{
			wt=wt+pos1[0][i]*w[i];
		}temp1=wt;cout<<"*"<<wt;
		for(i=0;i<n;i++)
			{
				val=val+pos1[0][i]*v[i];
			}temp2=val;cout<<"*"<<val;
             for(i=0;i<pop;i++)
             {
			for(k=0;k<n;k++)
			{
				post[i][k]=pos1[i][k];
			}}vtr=val;
             for(k=0;k<n;k++)
             {
             		posl[0][k]=pos1[0][k];
             }
			for(i=0;i<n;i++)
				{

					if(pos1[0][i]==1)
					{
						pos1[0][i]=0;
						temp1=temp1-w[i];
						temp2=temp2-v[i];
						//j=0;
						cout<<"entering"<<endl;
						for(j=0;j<n;j++)
						{
						if(pos1[0][j]==0)
						{
							pos1[0][j]=1;
							temp1=temp1+w[j];
							temp2=temp2+v[j];
							cout<<temp2<<"here also entering"<<endl;
							if(temp1<=c)
							{

							   if(temp2>val)
							   {
								   for(k=0;k<n;k++)
								   			{
								   				posl[0][k]=pos1[0][k];
								   			}
								   val=temp2;
                                    vtr=val;
								   wt=temp1;
							   }

							}
								   pos1[0][j]=0;
								   temp1=temp1-w[j];
								   temp2=temp2-v[j];
							//j++;
						}}
						pos1[0][i]=1;
						temp1=temp1+w[i];
						temp2=temp2+v[i];
					}
				}
             cout<<"see here carefully"<<val<<endl;
            //  vtr=val;
             for(i=0;i<pop;i++)
                          {
             			for(k=0;k<n;k++)
             			{
             				post[i][k]=pos1[i][k];
             			}}
             for(i=0;i<pop;i++)
              {
                  for(k=0;k<n;k++)
                   {
                         cout<<pos1[i][k];
                      }cout<<".";}
			cout<<"look here for posl"<<endl;
			for(k=0;k<n;k++)
			  {
			          cout<<posl[0][k];

			   }cout<<"*"<<vtr;
			cout<<endl;
}




int main() {
	int n,i,j;double b;
	int c;
	int res[10],index[500],np1,np2;//initialization
	int g=1,pop=80,maxgen=200;double w[500],v[500];
   double temp,posl[10][500],vtr=0,vtr1=0;
    temp=0;
   double h[500];
   int id[500];
   cout<<"ya===================================================";
   double f[500];
ifstream in("ya.txt");

ofstream out;

out.open("yaout.txt");
if(!in)
	{
	cout<<"cannot open";
	}
   in>>n;
cout << "no of items" << endl; //
	cout<<n;
	double pos[500][500],pos1[500][500],pos3[500][500],fpast=0;//butterflies initialization
	for(i=0;i<n;i++)
	{
        in>>b;
    	w[i]=b; //input

   	}

  for(i=0;i<n;i++)
	{
     in>>b;
	v[i]=b; //input
	}
	in>>c;
	for(i=0;i<n;i++)
	{
	    cout<<i+1<<".";
		cout<<w[i] ;
	    cout<<" "<<v[i]<<endl;
	}
            cout<<endl<<"--"<<endl;

	for(i=0;i<pop;i++)
	{cout<<endl;
	for(j=0;j<n;j++)
	{
	pos[i][j]=rand()%2;//random values for butterflies binary string 0 or 1
	cout<<pos[i][j];
	}
	}
	cout<<endl<<"----------------"<<endl;
	clock_t starts = clock();
       while(maxgen!=0)
         {
            cout<<"iteration starts-------------------------------------";
            for(i=0;i<pop;i++)
            	{
            	   for(j=0;j<n;j++)
            	    {
            	        pos3[i][j]=pos[i][j];
            	    }
            	}
          	  fitness(w,v,n,c,pop,pos,f);
          	  for(i=0;i<pop;i++)
          	  {
          	  	cout<<f[i]<<",";

              }
          	  sort(f,pos,pos1,n,pop,index);
          	  cout<<endl;
          	for(i=0;i<pop;i++)
          	  	{
          	      for(j=0;j<n;j++)
          	        {
          	            cout<<pos[i][j];
          	        }
          	      cout<<",";
          	    }
          	     cout<<"up and down"<<endl;
          	   for(i=0;i<pop;i++)
          	    {
          	        for(j=0;j<n;j++)

          	        {
          	            cout<<pos1[i][j];
          	        }
          	        cout<<",";
          	    }
          	cout<<endl<<"main function after sort"<<endl;
	            for(i=0;i<pop;i++)
	             {
	            	cout<<f[i]<<",";
	            }
	         cout<<endl<<"main function after sort"<<endl;
          	 cout<<endl<<"hieght"<<f[0]<<"index"<<index[0]<<"intems";
          	for(j=0;j<n;j++)
          	  	{
          	     	pos1[index[0]][j];
            	}
	         cout<<endl;
          	  for(i=0;i<pop;i++)
          	  {
          	  	for(j=0;j<n;j++)

          	  	{
          	     	pos[i][j]=pos1[i][j];
            	}
             }
           	np1=ceil(p*pop);//sub population 1 // @suppress("Function cannot be resolved")
           	np2=pop-np1;// sub ppulation2
             migoperator(np1,np2,pos,pos1,n);
            butadj(np1,np2,pos,pos1,n,index,maxgen);
            cout<<endl<<"*************before goa*****************"<<endl;
             for(i=0;i<pop;i++)
            { cout<<",";
               	for(j=0;j<n;j++)
               	{
               	  	cout<<pos1[i][j];
               	}
             }
            cout<<endl<<"*****************before goa**************"<<endl;
            frac(w,v,h,id,n);
            goa(pos1,w,v,c,h,n,pop,id,f);
             cout<<endl<<"**************after goa****************"<<endl;
             for(i=0;i<pop;i++)
            {
            	cout<<",";
               	for(j=0;j<n;j++)
               	{
               	  	cout<<pos1[i][j];
               	}
             }
            cout<<endl<<"***************after goa****************"<<endl;
        // imp(pos1,w,v,c,h,n,pop,id,f);
         mutl(pos1,w,v,c,n,pop);
         enhance(pos1,w,v,c,n,pop,id);
         enhance1(pos1,w,v,c,n,pop,id,h);
            for(i=0;i<pop;i++)
            {
               	for(j=0;j<n;j++)
               	{
               	  	pos[i][j]=pos1[i][j];
               	}
             }
			fitness(w,v,n,c,pop,pos,f);
            sort(f,pos,pos1,n,pop,index);
			maxgen--;
		    if(fpast>f[0])
			{
			for(i=0;i<pop;i++)
			{
		    	for(j=0;j<n;j++)
				{
                	pos[i][j]=pos3[i][j];

                }
	 }
    f[0]=fpast;
	 }
    else
	 {
	fpast=f[0];
	for(i=0;i<pop;i++)
   	{
    	for(j=0;j<n;j++)
		{
			pos[i][j]=pos1[i][j];
		}
	 }
	 }
	 cout<<"iteration completed------------------------------------------------------------------------------"<<endl;
	 }
       clock_t ends = clock();
     // imp(pos1,w,v,c,h,n,pop,id,f);
    //  mutl(pos1,w,v,c,n,pop);
       enhance(pos1,w,v,c,n,pop,id);
       enhance1(pos1,w,v,c,n,pop,id,h);
       fitness(w,v,n,c,pop,pos,f);
       	sort(f,pos,pos1,n,pop,index);
       	//out<<f[0];
     //  enhance1(pos1,w,v,c,n,pop,id);
       	enhance1(pos1,w,v,c,n,pop,id,h);

	fitness(w,v,n,c,pop,pos,f);
	sort(f,pos,pos1,n,pop,index);
	 cout<<f[0]<<"-";
	enhance2(pos1,w,v,c,n,pop,id,posl,vtr);
	for(i=0;i<n;i++)
	 {
		cout<<pos1[0][i]<<",";
	 }
cout<<f[0]<<"here";
for(i=0;i<n;i++)
	 {
		vtr1=vtr1+posl[0][i]*v[i];
	 }
cout<<vtr1;
out<<vtr1;
out<<endl;
cout<<"final2hh";
for(i=0;i<n;i++)
{
	out<<posl[0][i]<<",";
}
double time = ((double)(ends - starts))/CLOCKS_PER_SEC;
out<<time;
out.close();
}
