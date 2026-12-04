#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>


#define NOISE 0.05



#define mu 0.
#define sigma .1

int call;

double gauss_noise(void)
{
  double U1, U2, W, mult;
  static double X1, X2;

  if (call == 1)
    {
      call = !call;
      return (mu + sigma * (double) X2);
    }

  do
    {
      U1 = -1 + ((double) rand () / RAND_MAX) * 2;
      U2 = -1 + ((double) rand () / RAND_MAX) * 2;
      W = pow (U1, 2) + pow (U2, 2);
    }
  while (W >= 1 || W == 0);

  mult = sqrt ((-2 * log (W)) / W);
  X1 = U1 * mult;
  X2 = U2 * mult;

  call = !call;

  return (mu + sigma * (double) X1);
}



// GLOBAL

FILE* out_file;

double z_real;
double z_measured;

double sum_error_measure = 0;


//-------------------------------------------------------------------
// LOWPASS FIR
#define FIR_SIZE 8

double old_x[FIR_SIZE];
double sum_error_fir =0.;

void fir_init(void)
{
	int i;
	for(i=0;i<FIR_SIZE;i++)
		old_x[i]=z_real + gauss_noise()*NOISE;
		//old_x[i]=0.;
}

void fir(void)
{
	int i;
	double tmp;
	tmp=z_measured;
	for(i=FIR_SIZE-1;i>0;i--){
		tmp+=old_x[i];
		if(i>0)old_x[i]=old_x[i-1];
	}
	old_x[0]=z_measured;
	tmp=tmp/(FIR_SIZE);
	fprintf(out_file,"\t%f",tmp);

	sum_error_fir+= (z_real - tmp)*(z_real - tmp);


	

}

//-------------------------------------------------------------------
//   Luenenberger Observer

double lu_x;
double sum_error_lue;
#define L .8

void luene_init(void)
{

	lu_x=0.;
	sum_error_lue=0;

}



void luene_update(void)
{

    double delta = z_measured- lu_x;

     lu_x = lu_x+ L * (delta);


    sum_error_lue += (z_real - lu_x )*(z_real - lu_x);


    fprintf(out_file,"\t%f\n",lu_x);

}



//-------------------------------------------------------------------
//  IIR Filter form sum


//GLoabl
double count,mean;

double sum_error_iir;


void IIR_init(void)
{
        count=0;
        mean=0;
	sum_error_iir=0.;
}





void IIR_update(void)
{

    count += 1;
    double delta = z_measured- mean;
    mean += delta / count;

    sum_error_iir += (z_real - mean )*(z_real -mean);


    fprintf(out_file,"\t%f",mean);

    //return (count, mean, M2)
}


//-------------------------------------------------------------------
// KALMAN 

    //initial values for the kalman filter
    double x_est_last = 0;
    double P_last = 0.;
    //the noise in the system
    //double Q = 0.022;
    //double R = 0.617;

   //double Q = 0.002;
   //double R = 0.617;
    double Q=0.01;
    //double R=4.;
    double R=20.;
    
    double K;
    double P;
    double x_est;


    double sum_error_kalman = 0;

void kalman_init(void)
{


    x_est_last = z_real + gauss_noise()*NOISE;
    P_last=1.;
}


double kalman(void)
{


        //do a prediction
        double x_pre_est = x_est_last;
        double P_pre = P_last + Q;
        //measure

        //correct
	//calculate the Kalman gain
        K = P_pre * (1.0/(P_pre + R));

        x_est = x_pre_est + K * (z_measured - x_pre_est);
        P = (1- K) * P_pre;

        fprintf(out_file,"%f\t%f\t%f\t%f\t%f",z_real,z_measured,fabs(z_real-z_measured),x_est,fabs(z_real - x_est));

        sum_error_kalman += (z_real - x_est)*(z_real - x_est);
        sum_error_measure += (z_real-z_measured)*(z_real-z_measured);

        //update our last's
        P_last = P;
        x_est_last = x_est;


	return(x_est);



}

//-------------------------------------------------------------------
//-------------------------------------------------------------------

#define NUM_PONT 200 


int main() {

    z_real = 0.5; //the ideal value we wish to measure


    out_file=fopen("OUT","w");
    
    srand(0); //srand(time(0));



   fir_init();
   luene_init();
   IIR_init();
   kalman_init();
  
    
    for (int i=0;i<NUM_PONT;i++) {

        z_measured = z_real + gauss_noise()*NOISE; //the real measurement plus noise

	//mesure error starting
	if(i==0){
		sum_error_measure=0;
		sum_error_kalman=0;
		sum_error_fir=0;
		sum_error_iir=0;
		sum_error_lue=0;
	}

	// KALMAN FIRST AS THIS COMPUTES MESURED TOO
	kalman();
	IIR_update();
	fir();
	luene_update();
        
    }
    sum_error_measure=sqrt(sum_error_measure);;
    sum_error_kalman=sqrt(sum_error_kalman);;
    sum_error_fir=sqrt(sum_error_fir);;
    sum_error_iir=sqrt(sum_error_iir);;
    
    printf("Total error if using raw measured:  %f\n\n\n",sum_error_measure);


    printf("Total error if using FIR filter:\t\t %f",sum_error_fir);
    printf(" : %d%% \n",100-(int)((sum_error_fir/sum_error_measure)*100));

    printf("Total error if using Luene  filter:\t\t %f",sum_error_lue);
    printf(" : %d%% \n",100-(int)((sum_error_lue/sum_error_measure)*100));

	
    printf("Total error if using IIR  filter:\t\t %f",sum_error_iir);
    printf(" : %d%% \n",100-(int)((sum_error_iir/sum_error_measure)*100));
    
    printf("Total error if using kalman filter:\t\t %f",sum_error_kalman);
    printf(" : %d%% \n",100-(int)((sum_error_kalman/sum_error_measure)*100));
    
    return 0;
}
