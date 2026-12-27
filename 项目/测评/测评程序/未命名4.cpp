#include <bits/stdc++.h>
#include <fstream> 
#include <windows.h>
#define KEY_DOWN(vk_code) ((GetAsyncKeyState(vk_code) & 0x8000) ? 1 : 0)
#define KEY_UP(vk_code)   ((!(GetAsyncKeyState(vk_code) & 0x8000)) ? 1 : 0)
using namespace std;
int qwq=0,problemn;
//string A,CA="Hello,World!",Fwz="start \"\" \"D:/Dev-C++/测评/HW/HW.exe\"",Fwz_="D:/Dev-C++/测评/HW/HW.out";
vector <int> problemtime;
vector <string> CA;
vector <string> sryl;
vector <string> Fwz;
vector <string> Fwz_;
vector <string> Fwzin;
string Answer;
vector <int> problem;
vector <int> problemlines;
vector <string> problemtitle;
vector<vector<string> > problemdescribe;
void newproblem(){
	problemtime.push_back(1);//题目时间 
	cin>>problemtime[problemtime.size()-1];
}
int ceping(int problemnumber){
	freopen("problem.txt","r",stdin);
	int a;
	cin>>a;
	for(int i=1;i<=a;i++){
		int b[2];
		freopen(Fwzin[problemnumber].c_str(),"w",stdout);
		cout<<
		system(Fwz[problemnumber].c_str()); 
		Sleep(problemtime[problemnumber]);
		ifstream inFile(Fwz_[problemnumber].c_str());
	    if (!inFile){
	        cout<<"[Error]:Not found '"<<Fwz_[problemnumber]<<"'"<<endl;
	        return 0;
	    }
		else{
	    	getline(inFile,Answer);
			inFile.close();
		}
		if(Answer==CA[problemnumber]){
			system("cls");
			cout<<"AC"<<endl<<"按下→进入下一题"; 
			int i=0;
			while(!(KEY_DOWN(VK_RIGHT))){
				cout<<".";
				if(i==5){
					i=0;
					system("cls");
					cout<<"AC"<<endl<<"按下→进入下一题"; 
				}
				Sleep(500);
				i++;
			}
		}
		else{
			cout<<"WA";
		}
	}
	return 0;
}
int daoru(){
	freopen("problem.txt","r",stdin);
	int problemnumber=0;
	cin>>problemn;
	for(int k=0;k<problemn;k++){
		problemtime.push_back(1);
		problemlines.push_back(1);
		problemtitle.push_back("");
		sryl.push_back("");
		Fwz.push_back("");
		Fwz_.push_back("");
		Fwzin.push_back("");
		CA.push_back("");
		cin>>problemtime[k];
		cin>>Fwz[k];
		cin>>Fwz_[k];
		cin>>Fwzin[k];
		cin>>problemtitle[k];
		cin>>problemlines[k];
		cin.ignore(1000,'\n');
		for(int j=0;j<problemlines[k];j++){
			problemdescribe.push_back(vector<string>());
			problemdescribe[k].push_back("");
			getline(cin,problemdescribe[k][j]);
		}
		cin>>sryl[k];
		cin>>CA[k];
	}
}
void zuoti(int k){
	cout<<"时间限制:"<<problemtime[k]<<"ms"<<endl;
	cout<<"文件地址:"<<Fwz[k]<<endl;
	cout<<"输出文件地址:"<<Fwz_[k]<<endl;
	cout<<"题目:"<<problemtitle[k]<<endl<<"题目描述:"<<endl;
	for(int j=0;j<problemlines[k];j++){
		cout<<"    "<<problemdescribe[k][j]<<endl;
	}
}
int main(){
	cout<<"今天从哪题开始:";
	cin>>qwq;
	daoru();
	for(int z=qwq;z<=problemn;z++){
		zuoti(z-1);
		int i=0;
		cout<<endl<<"按下回车开始测试";
		while(!(KEY_DOWN(VK_RETURN))){
			cout<<".";
			if(i==5){
				i=0;
				system("cls");
				zuoti(z-1);
				cout<<endl<<"按下回车开始测试"; 
			}
			Sleep(500);
			i++;
		}
		ceping(z-1);
	}
}

