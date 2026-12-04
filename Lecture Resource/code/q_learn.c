//Q-leanring  MvM for MECHTRON 4AX3
#include <stdio.h>
#include <stdlib.h> 
#include<time.h> 


#define SIZE_X 4
#define SIZE_Y 3


/*-----------------------------------*/
// HISTORY OF STATES and actions 
#define MAX_PATH 1024


int path[MAX_PATH][3];
int path_pos;


void add_path(int x,int y,int a)
{
	path[path_pos][0]=x;
	path[path_pos][1]=y;
	path[path_pos][2]=a;
	path_pos++;
}


void pop_path(int*x, int* y,int* a)
{
	if(path_pos>0){
		path_pos--;
		*x=path[path_pos][0];
		*y=path[path_pos][1];
		*a=path[path_pos][2];
	}
}

void clear_path(void)
{
	path_pos=0;
}


int is_back_path(void)
{
	return(path_pos>0);
}

/*-----------------------------------*/



double QVal[SIZE_X][SIZE_Y][4]; // STATES AND ACTIONS




/*-----------------------------------*/


void init_world(void)
{
	int i,j,a;
	for(i=0;i<SIZE_X;i++){
		for(j=0;j<SIZE_Y;j++){
			for(a=0;a<4;a++)QVal[i][j][a]=0.;
			
		}
	}
}




// print it upside down so 0,0 is lower left
void print_world(void)
{
        int i,j,a;


        //for(j=SIZE_Y-1;j>=0;j--){
        for(j=0;j<SIZE_Y;j++){
        	for(i=0;i<SIZE_X;i++){
			for(a=0;a<4;a++) printf("%+1.3f ",QVal[i][j][a]);
			printf("\t");
                }
		printf("\n");
        }
}

// THESE FUNCTIONS DEFINE THE WORLD, TO CHANGE THE WORKK CHANGE HERE

double get_reward(int x,int y)
{
        if((x==3)&&(y==0))return(1); //WIN
        if((x==3)&&(y==1))return(-1); // LOOSE
        return(0);

}


int is_end(int x,int y)
{
        if((x==3)&&(y==0))return(1); //WIN
        if((x==3)&&(y==1))return(1); // LOOSE
        return(0);
}

// THis is to block cells for  walls
int can_go(int x,int y)
{
	if((x==1)&&(y==1))return(0);
	return(1);

}


void go_start(int *x,int *y)
{
	*x=0;*y=0;
}

/*-----------------------------------*/
// ACTIONS: // 1 X+ 2 X- 3 y+ 4 y-


void go_next_state(int* x, int* y, int action)
{
	double o_x=*x;
	double o_y=*y; 
	switch(action){
		case 1:
			*x=*x+1;if(*x>SIZE_X-1)*x=SIZE_X-1;break;
		case 2:
			*x=*x-1;if(*x<0)*x=0;break;
		case 3:
			*y=*y+1;if(*y>SIZE_Y-1)*y=SIZE_Y-1;break;
		case 4:
			*y=*y-1;if(*y<0)*y=0;break;
	}
	// CHECK THE BLOCKED WALLES
	////if((*x==1)&&(*y==1)){
	if(can_go(*x,*y)==0){
		*x=o_x;
		*y=o_y;
	}
}


// WITHER RANDOM OR GREEDY or FOLLWOING POLICY,

//we pass x,y so we can run a policy too.

//#define GREED

double eps;

int choose_action(int x,int y)
{
	int act;

	double ex=(double)rand() / (double)RAND_MAX ;

	if(ex>eps){
		return(rand()%4+1);
	}

	// CHOOSE  GREEDY to Policy
	int a;
	int b_act=0;
	double max=-1000;
	for(a=1;a<=4;a++){//all actions find max action
		if(QVal[x][y][a-1]>max){
			b_act=a;
			max=QVal[x][y][a-1];
		}
	}
	act=b_act;
	return(act);
}



/*-----------------------------------*/
// WE MAKE A POLICY OUT OF THE VALUE FUNCTIOPN
//FOR EACH CELL DETERMINE BEST MOVE


int policy[SIZE_X][SIZE_Y];

void make_policy(void)
{
        double m_rew;
	int m_act;
        int i,j,a;
        for(i=0;i<SIZE_X;i++){
                for(j=0;j<SIZE_Y;j++){
			m_rew=-100000;
			m_act=0;
                        for(a=0;a<4;a++){//ALL ACTIONS
				if(QVal[i][j][a]>m_rew){
					m_rew=QVal[i][j][a];
					m_act=a+1;
				}
                        }
			policy[i][j]=m_act;
			//printf("BEST %d %d %d \n",i,j,m_act);
                }
        }

}

void print_policy(void)
{
        int i,j;

        //for(j=SIZE_Y-1;j>=0;j--){
        for(j=0;j<SIZE_Y;j++){
                for(i=0;i<SIZE_X;i++){
                        //printf("%d\t",policy[i][j]);
			if(policy[i][j]==0)printf(" _ ");
			if(policy[i][j]==1)printf(" R ");
			if(policy[i][j]==2)printf(" L ");
			if(policy[i][j]==3)printf(" D ");
			if(policy[i][j]==4)printf(" U ");
                }
                printf("\n");
        }
}



/*-----------------------------------*/
#define ALPHA  .2
#define GAMMA  .9
// ONE STEP OF Q-LEARBNING
void iterate(void)
{
	int i,j;
	int act,a;
	int x,y;
	go_start(&x,&y);
	clear_path();
	
	while(1){
		act=choose_action(x,y);
		//printf("Action at %d %d  %d \n",x,y,act);
		i=x;j=y;
		go_next_state(&x,&y,act);

		double reward=get_reward(x,y);
		//double reward=get_reward(x,y) -.02;
		
		// FIND MAX
		double max=-1000.;
		for(a=0;a<4;a++){
			if(QVal[x][y][a]>max)max=QVal[x][y][a];
		}
		QVal[i][j][act-1]+= ALPHA*(  reward  + GAMMA*(max - QVal[i][j][act-1]));
		
		if(is_end(x,y)){printf("NEXT EP \n");break;};
	}

	// Decay exploration
	eps=eps*0.99;
	if(eps<0.01)eps=0.01;
}

/*------------------------------------------------------------------------------*/

#define NUM_ITER  100




int main(void)
{
	int i;
	srand(time(0));
	eps=1;
	init_world();
	print_world();

	for(i=0;i<NUM_ITER;i++){
		iterate();
		print_world();
	}

	make_policy();
	print_policy();



	return(0);
}
