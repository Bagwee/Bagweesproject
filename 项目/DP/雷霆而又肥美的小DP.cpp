#include<bits/stdc++.h>
#include<windows.h>
using namespace std;
vector <int> a;
vector <int> b;
int n,m,x=0,y=0,bs=0;
char map_[1000][1000]={};
void mapout(){
	system("cls");
	for(int i=0;i<n;i++){
		for(int j=0;j<m;j++){
			if(i==x&&j==y){
				cout<<'*';
			}
			else{
				cout<<map_[i][j];
			}
		}
		cout<<'\n';
	}
}
void randmap(){
	srand(time(0));
	n=10+rand()%50;
	m=10+rand()%50;
	for(int i=0;i<n;i++){
		for(int j=0;j<m;j++){
			int c;
			if(i==0&&j==0||i==n-1&&m-1==j||i==0&&j==1||i==n-1&&j==m-2){
				map_[i][j]='.';
				continue;
			}
			c=1+rand()%50;
			if(c>40){
				map_[i][j]='#';
			}
			else{
				map_[i][j]='.';
			}
		}
	}
}
int main(){
	randmap();
	a.push_back(0);
	b.push_back(0);
	bs++;
	while(x!=n-1||y!=m-1){
		if(y+1<m&&a[bs-1]!=y+1&&map_[x][y+1]!='#'){
			a.push_back(y);
			b.push_back(x);
			bs++;
			y+=1;
		}
		else if(x+1<n&&b[bs-1]!=x-1&&map_[x+1][y]!='#'){
			a.push_back(y);
			b.push_back(x);
			bs++;
			x+=1;
		}
		else if(y-1<n&&a[bs-1]!=y-1&&map_[x][y-1]!='#'){
			a.push_back(y);
			b.push_back(x);
			bs++;
			y-=1;
		}
		else if(y-1>=0&&a[bs-1]!=y-1&&map_[x][y-1]!='#'){
			a.push_back(y);
			b.push_back(x);
			bs++;
			y-=1;
		}
		else{
			map_[x][y]='#';
			x=b[bs-1];
			y=a[bs-1];
			bs--;
			a.pop_back();
			b.pop_back();
		}
		mapout();
		Sleep(50);
	}
}

