// Motecarlo SImulation Based leanring  MvM for MECHTRON 4AX3

#include <stdio.h>
#include <stdlib.h> 
#include<time.h> 


#define SIZE_X 4
#define SIZE_Y 3


/*-----------------------------------*/
// HISTORY OF STATES
#define MAX_PATH 1024


int path[MAX_PATH][2];
int path_pos;


void add_path(int x,int y)
{
	path[path_pos][0]=x;
	path[path_pos][1]=y;
	path_pos++;
}


void pop_path(int*x, int* y)
{
	if(path_pos>0){
		path_pos--;
		*x=path[path_pos][0];
		*y=path[path_pos][1];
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

double world[SIZE_X][SIZE_Y];




/*-----------------------------------*/


void init_world(void)
{
	int i,j;
	for(i=0;i<SIZE_X;i++){
		for(j=0;j<SIZE_Y;j++){
			world[i][j]=0;
		}
	}
}




// print it upside down so 0,0 is lower left
void print_world(void)
{
        int i,j;


        //for(j=SIZE_Y-1;j>=0;j--){
        for(j=0;j<SIZE_Y;j++){
        	for(i=0;i<SIZE_X;i++){
                        printf("%+1.3f\t",world[i][j]);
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


int choose_action(int x,int y)
{
	int act;
	act=rand()%4+1;
	// DECIDE IF RANDOM OR POLICY
	return(act);

	// CHOOSE BEST CURREWNT ACTION
	int a;
	int b_act=act;
	double max=-1000;
	int i,j;
	for(a=1;a<=4;a++){//all actions
		if(world[i][j]>world[x][y]){
			i=x;j=y;
			go_next_state(&i,&j,a);
			b_act=a;
			max=world[i][j];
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
	int x,y;
        int i,j,a;
        for(i=0;i<SIZE_X;i++){
                for(j=0;j<SIZE_Y;j++){
			m_rew=world[i][j];
			m_act=0;
                        for(a=1;a<=5;a++){//ALL ACTIONS
				x=i;y=j;
				go_next_state(&x,&y,a);
				if(world[x][y]>m_rew){
					m_rew=world[x][y];
					m_act=a;
				}
				
				
                                // Check all moves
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
// ONE STEP OF Q-LEARBNING
void iterate(void)
{
	int i,j;
	int x,y;
	go_start(&x,&y);
	clear_path();
	
	i=0;
	while(i<MAX_PATH){
	
		if(is_end(x,y)){
		//EVALUATE
			printf("RESET \n");

			// BACKPROBAGATE REWARD
			double reward=get_reward(x,y);
			world[x][y]=reward;
			while(is_back_path()){
				pop_path(&x,&y);
				reward=world[x][y] + ALPHA * (reward- world[x][y]);	
				// WE CAN ADD A PANELTY PER STEP TO REWARD FAST PATH
				//reward=world[x][y] + ALPHA * (reward- world[x][y]) -.1 ;	
				world[x][y]=reward;
			}
			go_start(&x,&y);
			clear_path();
	
			return;
		}else{
		// EXPLORE
			int act=choose_action(x,y);
			go_next_state(&x,&y,act);
			add_path(x,y);
		}
		i++;
		//printf("AT %d %d \n",x,y);
	}
}

/*------------------------------------------------------------------------------*/

#define NUM_ITER  2000



int main(void)
{
	int i;
	srand(time(0));
	init_world();
	print_world();

	for(i=0;i<NUM_ITER;i++){
		printf("NEXT \n");
		iterate();
		print_world();
	}

	make_policy();
	print_policy();



	return(0);
}
