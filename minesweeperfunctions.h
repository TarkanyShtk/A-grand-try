extern int square[9][9],screen[9][9],X[8],Y[8];
extern int i,j,l,c,flag;

void initialization();
void boardassign();
void demonstration();
int getinputX();
int getinputY();
void clear(int x,int y);
int clickoutput(int x,int y);
int markoutput(int x,int y);
int getoperation(int y,int x);
int condition(int flag);
int result(int flag);
void BOOT();