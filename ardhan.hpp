/*
version 2.0

아두이노 라이브러리와 유사한 함수들을 정의하고
윈도우즈환경에서 한글을 입출력하는 목적으로 작성됨
사용자가 작성한 프로그램은
	(1) void Main()함수가 있거나 ('M'이 대문자)
	(2) void setup(), void loop()가 둘 다 있어야 한다.

2023년05월 생성(작성자: 목포대학교 전기공학과 박장현)
2024년02월17일: printxy(), clear() 함수들 추가
2024년05월23일: delay(), print(double,digit) 수정
2024년06월30일: tone()함수 추가
2024년07월01일: println()함수 추가, print()함수의 줄바꿈 삭제
2024년07월25일: SevenSeg, Led, LedBar클래스 추가
2024년08월01일: std::string을 문자열형으로 사용
2025년01월03일: 아두이노처럼 string과 String을 구분

*/
#pragma once


#include <iostream>
#include <cstdio>
#include <cmath>
#include <ctime>
#include <cstdlib>
#include <locale>
#include <cstdarg>
#include <string> 
#include <sstream> //str(double) 내의 std::stringstream
#include <iomanip> //str(double) 내의 std::setprecision()
#include <bitset>

typedef const char* string;
typedef unsigned char byte;

//typedef std::string String;
class String: public std::string {
public:
    using std::string::string;//모든 생성자 상속
    
    //복사생성자
    String(const std::string& str) : std::string(str) {}
    String(const String& other) : std::string(other) {}
    
    String(int n, int base=10){
		if (base==16){
				std::stringstream ss;
                ss << "0x" << std::hex << n; // 16진수 문자열 생성
                this->assign(ss.str());
        }else if(base==8){
				std::stringstream ss;
                ss << "0o" << std::oct << n; // 8진수 문자열 생성
                this->assign(ss.str());
		}else if (base == 2){
				if (n == 0) this->assign("0b0"); // 0인 경우 특별 처리
				std::string binary = std::bitset<32>(n).to_string(); // 32비트 이진수로 변환
				this->assign("0b"+binary.substr(binary.find('1'))); // 첫 번째 '1' 이후부터 반환
		} else {
				this->assign(std::to_string(n));
		}
	}

    String(double n, int digits=2) {
		std::stringstream ss;
		ss << std::fixed << std::setprecision(digits)<<n;
		this->assign(ss.str()); 
    }
    
	// (int)연산자 오버로딩: int a=input() 을 가능하게 함
	operator int() const {
		int ret=0;
		try{
			ret= std::stoi(*this);
		} catch (const std::invalid_argument& e) {
			std::cerr <<"오류:int형식이 아니거나 범위 밖의 수." << std::endl;
			std::exit(1);
		}
		return ret;
	}
	
	// (double)연산자 오버로딩: double a=input() 을 가능하게 함
	operator double() const {
		double ret = 0;
		try{
			ret = std::stod(*this);
		} catch (const std::invalid_argument& e) {
			std::cerr <<"오류:double형식이 아님." << std::endl;
			std::exit(1);
		}
		return ret;
	}
	
	//2024_02_14 : (unsigned int) 캐스팅 연산자 오버로드
	operator unsigned int() const {
		long long ret=0;
		try{
			ret= std::stoll(*this);
		} catch (const std::invalid_argument& e) {
			std::cerr <<"오류: unsigned int형식이 아니거나 범위 밖의 수" << std::endl;
			std::exit(1);
		}
		return (unsigned int)ret;
	}

	//2025년01월07일 : (char) 캐스팅 연산자 오버로드
	operator char() const {
		int ret=0;
		try{
			ret= std::stoi(*this);
		} catch (const std::invalid_argument& e) {
			std::cerr <<"오류: char형이 아니거나 범위 밖의 수." << std::endl;
			std::exit(1);
		}
		return (char)ret;
	}

	//2025년01월07일 : (byte) 캐스팅 연산자 오버로드
	operator byte() const {
		long long ret=0;
		try{
			ret= std::stoll(*this);
		} catch (const std::invalid_argument& e) {
			std::cerr <<"오류: byte형식이 아니거나 범위 밖의 수." << std::endl;
			std::exit(1);
		}
		return (byte)ret;
	}
};

//from arduino.h in github
#define PI			3.1415926535897932384626433832795
#define HALF_PI		1.5707963267948966192313216916398
#define TWO_PI		6.283185307179586476925286766559
#define DEG_TO_RAD	0.017453292519943295769236907684886
#define RAD_TO_DEG	57.295779513082320876798154814105
#define EULER		2.718281828459045235360287471352

//2024년01월30일 print()계열, input()계열 함수들 추가
#define DEC 10
#define HEX 16
#define OCT 8
#define BIN 2

//2024년7월25일 : 텍스트 색상 추가
#define BLACK 			0 // 검정색
#define DARK_BLUE 		1 // 어두운 파란색
#define DARK_GREEN 		2 // 어두운 초록색
#define DARK_CYAN 		3 // 어두운 청록색
#define DARK_RED 		4 // 어두운 빨간색
#define DARK_MAGENTA 	5 // 어두운 자홍색
#define DARK_YELLOW 	6 // 어두운 노란색
#define LIGHT_GRAY 		7 // 밝은 회색
#define DARK_GRAY 		8 // 어두운 회색
#define BLUE 			9 // 파란색
#define GREEN 			10 // 초록색
#define CYAN 			11 // 청록색
#define RED 			12 // 빨간색
#define MAGENTA 		13 // 자홍색
#define YELLOW			14 // 노란색
#define WHITE			15 // 흰색


//2024년8월23일 추가
#define PRESS	  	1
#define RELEASE		0

namespace __WIN__ {
	#include <windows.h> //SetConsoleOutputCP(),Sleep()

	LARGE_INTEGER freq;        // 카운터의 주파수
    LARGE_INTEGER start;       // 시작 시간과 종료 시간

	
	//2024년02월17일 추가: micros() 구현
	void SleepMicros(unsigned int microsecs) {
		LARGE_INTEGER begin, end;
		QueryPerformanceCounter(&begin);
		unsigned int duration = (freq.QuadPart * microsecs) / 1000000;
		do {
			QueryPerformanceCounter(&end); // 현재 시간을 측정합니다.
		// 시작 시간으로부터 지정된 마이크로초만큼 지날 때까지 반복합니다.
		} while (end.QuadPart - begin.QuadPart < duration);
	}
	
	//2024년02월17일 추가: printxy() 구현
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	
	void setxy(int x, int y) {
		COORD pos = {(SHORT)x, (SHORT)y};//좌표생성
		SetConsoleCursorPosition(hConsole, pos);//캐럿위치설정
	}

	void hideCaret() {
		CONSOLE_CURSOR_INFO cursorInfo;
		GetConsoleCursorInfo(hConsole, &cursorInfo);//현재 커서 정보 읽기
		cursorInfo.bVisible = FALSE; // 커서를 숨김
		SetConsoleCursorInfo(hConsole, &cursorInfo);
	}

	// 콘솔 창에서 커서를 다시 보이게 하는 함수
	void showCaret() {
		CONSOLE_CURSOR_INFO cursorInfo;	// 현재 캐럿 정보 일기
		GetConsoleCursorInfo(hConsole, &cursorInfo);
		cursorInfo.bVisible = TRUE;		// 캐럿를 보임
		SetConsoleCursorInfo(hConsole, &cursorInfo);
	}
	
	//2024/07/24: 전역객체의 생성자에서 특수문자 사용이 가능하도록
	__attribute__((constructor))//*gcc*에서만 아래 함수를 바로 실행
	void enableHangul(){ 		//이 함수는 여기서 바로 실행된다.(gcc에서만)
		SetConsoleOutputCP(CP_UTF8);// 한글 출력
		SetConsoleCP(CP_UTF8);	    // 한글 입력
	}
	
	//2024년7월25일 추가
	void setColor(int v) {
		SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), v);
	}
	
	//2024년7월28일 keyInterrupt를 위해서 추가
	//2024년8월23일 volatile 키워드를 반드시 붙여야한다
	#define NUM_KEY_INTR 8
	volatile char keyArr[NUM_KEY_INTR];
	void(* volatile keyFnArr[NUM_KEY_INTR])();
	volatile byte nKeyFn = 0;
	volatile bool keyMode[NUM_KEY_INTR];

    HANDLE hStdin = GetStdHandle(STD_INPUT_HANDLE);
    HANDLE hKeyThread = NULL;
	DWORD WINAPI keyThreadFn(LPVOID lpParam){
		while(1){
			INPUT_RECORD ir[128];
			DWORD numRead;
			//printf("Click in the console window. Press 'q' to quit.\n");
			ReadConsoleInput(hStdin, ir, 128, &numRead);
			for (DWORD i=0; i<numRead; i++) {
				if (ir[i].EventType == KEY_EVENT) {
					KEY_EVENT_RECORD ker = ir[i].Event.KeyEvent;
					char ch = ker.uChar.AsciiChar;
					for(int j=0;j<nKeyFn;j++){
						if (keyArr[j]==ch){
							if((ker.bKeyDown and keyMode[j]==PRESS)
								or (!ker.bKeyDown and keyMode[j]==RELEASE))
								keyFnArr[j]();
						}
					}
					
				}
			}
		}
		return 0;
    }

	int createKeyThread(){
	    DWORD threadId;
		hKeyThread = CreateThread(
			NULL,			// 기본 보안 속성
			0,				// 기본 스택 크기
			keyThreadFn,	// 스레드 함수
			NULL,			// 스레드 함수 매개변수
			0,				// 즉시 실행 플래그
			&threadId		// 스레드 ID 저장
		);
		if (hKeyThread == NULL) {
			std::printf("CreateKeyThread failed (%d)\n", (int)GetLastError());
			return 1;
		}
		return 0;
		// 스레드가 종료될 때까지 대기
		//WaitForSingleObject(hThread, INFINITE);
		//CloseHandle(hThread);
	}

	void addIntr(char key, void(*func)(), bool mode ){
		if(nKeyFn == 0) __WIN__::createKeyThread();
		__WIN__::keyArr[nKeyFn] = key;
		__WIN__::keyFnArr[nKeyFn] = func;
		__WIN__::keyMode[nKeyFn] = mode;
		nKeyFn += 1;
		//printf("nKeyFn:%d",nKeyFn);
	}

	void closeKeyThread(){
		CloseHandle(hKeyThread);
	}
}//__WIN__ namespace####################################################


void Main() __attribute__((weak));
void setup() __attribute__((weak));
void loop() __attribute__((weak));

void delay(unsigned int d) {__WIN__::Sleep(d);}
void delayMicroseconds(unsigned int us){__WIN__::SleepMicros(us);}

int random(int max){ return std::rand()%max;}
int random(int min, int max){return min+std::rand()%(max-min);}

#define sq(x) 		 ((x)*(x))
#define round(x)     ((x)>=0?(int)((x)+0.5):(int)((x)-0.5))
#define radians(deg) ((deg)*DEG_TO_RAD)
#define degrees(rad) ((rad)*RAD_TO_DEG)

#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
using std::abs;

#define constrain(amt,low,high) ((amt)<(low)?(low):((amt)>(high)?(high):(amt)))

int map(int x, int fromLow, int fromHigh, int toLow, int toHigh){
	return  (int)((x-fromLow)*(toHigh-toLow)/(double)(fromHigh-fromLow)+toLow);
}

using std::sin;
using std::cos;
using std::tan;


// print()관련 함수들
void print(string s){std::cout<<s;}
void print(String s){std::cout<<s;}
void print(int n, int base=DEC){std::cout<<String(n, base);}
void print(unsigned int n, int base=DEC){std::cout<<String((int)n, base);}
void print(double n, int dg=2) {std::printf("%.*f",dg,n);}
void print(bool b){std::cout<< (b ? "true":"false");}

void print(char n, int base=DEC){print((int)n,base);}
void print(byte n, int base=DEC){print((int)n,base);}

//2024년7월1일: println()함수들 추가
void println(){std::cout<<std::endl;}
void println(string s){std::printf("%s\n",s);}
void println(String s){std::cout<<s<<std::endl;}
void println(int n, int base=DEC){
	std::cout<<String(n,base)<<std::endl;
}
void println(unsigned int n,int base=DEC){
	std::cout<<String((int)n,base)<<std::endl;
}

void println(double n,int dgs=2){
	std::printf("%.*f\n",dgs,n);
}
void println(bool b){std::printf(b?"true\n":"false\n");}

void println(byte n, int base=DEC){ println((int)n, base);}
void println(char n, int base=DEC){println((int)n,base);}


// String을 이용하면 (int), (double), 등으로 자동 캐스팅됨
// int a = input(); 이나 double n=input()이 가능함

String input(string header){
	std::cout << header;
	String userInput;
	//__WIN__::SetConsoleCP(CP_UTF8) 이 실행되어야
	// 한글 입력이 정상적으로 된다.
	__WIN__::showCaret();
	std::cin >> userInput;
	__WIN__::hideCaret();
	return userInput;
}
String input(){return input("");}


unsigned int micros(){
	__WIN__::LARGE_INTEGER end;
	__WIN__::QueryPerformanceCounter(&end);
	double t = (double)(end.QuadPart-__WIN__::start.QuadPart)/__WIN__::freq.QuadPart;
	return (unsigned int)(t*1e6);
}
unsigned int millis(){return micros()/1000;}

//2024년02월17일: printxy()함수들 추가
void printxy(int x, int y){__WIN__::setxy(x,y);}
void printxy(int x, int y, String s){
	__WIN__::setxy(x,y);
	print(s);
}
void printxy(int x, int y, string s){
	__WIN__::setxy(x,y);
	print(s);
}
void printxy(int x, int y, int n, int base=DEC){
	__WIN__::setxy(x,y);
	print(n, base);
}
void printxy(int x, int y, unsigned int n, int base=DEC){
	__WIN__::setxy(x,y);
	print(n, base);
}

void printxy(int x, int y, double d, int digits=2){
	__WIN__::setxy(x,y);
	print(d, digits);
}

void printxy(int x, int y, bool b){
	__WIN__::setxy(x,y);
	print(b);
}

void clear(){system("cls"); __WIN__::setxy(0,0);}

//2024년07월25일 추가
void setTextColor(int c){__WIN__::setColor(c);}
void resetTextColor(){std::printf("\x1b[0m");}

//2024년6월30일 추가 ---------------------------------------
void tone(int freq, int ms){__WIN__::Beep(freq,ms);}//ms>=100권고
// PC에서는 NOTE_B0~NOTE_G2까지는 소리가 안 난다.
#define NOTE_A2  110
#define NOTE_AS2 117
#define NOTE_B2  123
#define NOTE_C3  131
#define NOTE_CS3 139
#define NOTE_D3  147
#define NOTE_DS3 156
#define NOTE_E3  165
#define NOTE_F3  175
#define NOTE_FS3 185
#define NOTE_G3  196
#define NOTE_GS3 208
#define NOTE_A3  220
#define NOTE_AS3 233
#define NOTE_B3  247
#define NOTE_C4  262
#define NOTE_CS4 277
#define NOTE_D4  294
#define NOTE_DS4 311
#define NOTE_E4  330
#define NOTE_F4  349
#define NOTE_FS4 370
#define NOTE_G4  392
#define NOTE_GS4 415
#define NOTE_A4  440
#define NOTE_AS4 466
#define NOTE_B4  494
#define NOTE_C5  523
#define NOTE_CS5 554
#define NOTE_D5  587
#define NOTE_DS5 622
#define NOTE_E5  659
#define NOTE_F5  698
#define NOTE_FS5 740
#define NOTE_G5  784
#define NOTE_GS5 831
#define NOTE_A5  880
#define NOTE_AS5 932
#define NOTE_B5  988
#define NOTE_C6  1047
#define NOTE_CS6 1109
#define NOTE_D6  1175
#define NOTE_DS6 1245
#define NOTE_E6  1319
#define NOTE_F6  1397
#define NOTE_FS6 1480
#define NOTE_G6  1568
#define NOTE_GS6 1661
#define NOTE_A6  1760
#define NOTE_AS6 1865
#define NOTE_B6  1976
#define NOTE_C7  2093
#define NOTE_CS7 2217
#define NOTE_D7  2349
#define NOTE_DS7 2489
#define NOTE_E7  2637
#define NOTE_F7  2794
#define NOTE_FS7 2960
#define NOTE_G7  3136
#define NOTE_GS7 3322
#define NOTE_A7  3520
#define NOTE_AS7 3729
#define NOTE_B7  3951
#define NOTE_C8  4186
#define NOTE_CS8 4435
#define NOTE_D8  4699
#define NOTE_DS8 4978
//---------------------------------------------------
//2024년7월28일 추가
void attachInterrupt(string str, void(*func)(), bool mode=PRESS){
	__WIN__::addIntr(str[0],func,mode);
}
void attachInterrupt(char ch, void(*func)(), bool mode=PRESS){
	__WIN__::addIntr(ch,func,mode);
}

//2024년07월24일 추가;8월4일 수정
class SevenSeg{
	public:
		SevenSeg(byte c=RED):color(c){}
		void show(int x,int y){x0=x;y0=y;this->clear();}
		void clear(){
			_offAll();_offDP();
			for(int k=0;k<7;k++) isOn[k]=0;//buffer clear
			printxy(0,y0+3);//caret을 그 다음 줄로
		}
		void setNumber(int n){//dp는 상태 유지
			if (n<0 or n>9 or n==_num) return; else _offAll();
			for(int i=0;i<7;i++) isOn[i]=tbl[n][i];
			_redraw(n);
			printxy(0,y0+3);//caret을 그 다음 줄로
		}
		void on(string s1,string s2="",string s3="", string s4="",
			string s5="", string s6="", string s7=""){
			if(0<  _on(s1)+_on(s2)+_on(s3)+_on(s4)+_on(s5)
			      +_on(s6)+_on(s7)){
				_redraw(-1);
				printxy(0,y0+3);//caret을 그 다음 줄로
			}
		}
		void off(string s1,string s2="",string s3="", string s4="",
			string s5="", string s6="",string s7=""){
			if(0> _off(s1)+_off(s2)+_off(s3)+_off(s4)
			     +_off(s5)+_off(s6)+_off(s7)){
				_redraw(-1);
				printxy(0,y0+3);//caret을 그 다음 줄로
			}
		}
		void setColor(int c){color=c;}
		
	private:	
	    int x0, y0, color, _num;
   		void _offAll() {//isOn[]배열은 *유지*하고 표시등만 모두 끔
			setTextDarkGray();
			printxy(x0,y0,  "▄■■▄");
			printxy(x0,y0+1,"█■■█");
			printxy(x0,y0+2,"▀■■▀");//"▀■■▀▪");
			resetTextColor();
			_num=-1;
		}
		void _onDP(){
			setTextColor(color);
			printxy(x0+4,y0+2,"▪");
			isOn[7]=1;
			resetTextColor();
		}
		void _offDP(){
			printxy(x0+4,y0+2,"\x1b[38;5;236m▪");
			isOn[7]=0;
			resetTextColor();
		}
   		bool isOn[8], tbl[10][7]={
			{1,1,1,1,1,1,0},/*[0]*/ {0,1,1,0,0,0,0},//[1]
			{1,1,0,1,1,0,1},/*[2]*/	{1,1,1,1,0,0,1},//[3]
			{0,1,1,0,0,1,1},/*[4]*/	{1,0,1,1,0,1,1},//[5]
			{1,0,1,1,1,1,1},/*[6]*/	{1,1,1,0,0,0,0},//[7]
			{1,1,1,1,1,1,1},/*[8]*/	{1,1,1,1,0,1,1},//[9]
		};
		const string tag[8]={"a","b","c","d","e","f","g","dp"};
		int _on(String s){
			if(s=="") return 0;
			else if(s=="dp") {_onDP(); return 0;}
			int r = 0;
			if(s=="all"){
				for(int i=0;i<7;i++,r++) isOn[i]=1;
				_onDP();
			} else {
				for(int i=0;i<7;i++)
					if(s==tag[i]) {isOn[i]=1;r++;}
			} 
			return r;
		}
		int _off(String s){
			if(s=="") return 0;
			else if(s=="dp") {_offDP(); return 0;}
			int r = 0;
			if(s=="all"){
				for(int i=0;i<7;i++,r--) isOn[i]=0;
				_offDP();
			} else {
				for(int i=0;i<7;i++)
					if(s==tag[i]) {isOn[i]=0;r--;}
			}
			return r;
		}
		void _redraw(int n=-1){
			_offAll();
			setTextColor(color);
			if(isOn[0]) printxy(x0+1,y0,"■■");
			if(isOn[1]) {//B
					printxy(x0+3,y0,  "▄");
					printxy(x0+3,y0+1, isOn[2] ? "█":upRect);
					restoreBGColor();
			}
			if(isOn[2]){//C
					printxy(x0+3,y0+1, isOn[1] ? "█":lowRect);
					restoreBGColor();
					printxy(x0+3,y0+2,"▀");
			}
			if(isOn[3])printxy(x0+1,y0+2,"■■");//D
			if(isOn[4]){//E
					printxy(x0,y0+1, isOn[5] ? "█":lowRect);
					restoreBGColor();
					printxy(x0,y0+2,"▀");
			}
			if(isOn[5]){//F
					printxy(x0,y0,  "▄");
					printxy(x0,y0+1,isOn[4]?"█":upRect);
					restoreBGColor();
			}
			if(isOn[6]) printxy(x0+1,y0+1,"■■");//G
			_num = n;
			resetTextColor();
		}
		//"\x1b[38;5;{}m"폰트색 "\x1b[48;5;{}m"배경색
		void setTextDarkGray(){std::printf("\x1b[38;5;236m");}
		string upRect="\x1b[48;5;236m▀";//배경색이 진회색
		string lowRect="\x1b[48;5;236m▄";//배경색이 진회색
		void restoreBGColor(){resetTextColor();setTextColor(color);}
};

class Led{//2024년7월25일 추가
public://배경색은 0,1 두 가지
		Led(int c=RED, int bgc=0):color(c),bgColor(bgc){}
		void show(int x, int y){x0=x; y0=y;	off();}
		void on() {setTextColor(color);set();}
		void off(){setBGColorToOff();set();}
		void setColor(int c){color=c;}
		//아래 함수는 사용자가 호출할 일은 없다(상속되어 사용)
		void _setBGColor(int bgc){bgColor=bgc;}
		void _on(int c){setTextColor(c);set();}
	private:
		int x0, y0, color, bgColor;
		void setBGColorToOff(){//232(가장어두운회색)~255(흰색)
			std::printf(bgColor? "\x1b[38;5;235m":"\x1b[38;5;236m");
		}
		void set(){printxy(x0,y0,"█"); resetTextColor();}
};

class LedBar{//2024년7월26일 추가
private:
	Led* leds;
	int x0, y0, cnt;
public:
	LedBar(int n,int c=RED):cnt(n){
		leds = new Led[n];
		for(int i=0;i<n;i++) leds[i]=Led(c,i%2);
	}
	~LedBar() {delete[] leds;} //소멸자
	void show(int x,int y){
		x0=x;y0=y;
		for(int i=0;i<cnt;i++) leds[i].show(x0+i,y0);
	}
	void on(int i){if(i>=cnt) return;leds[i].on();}
	void off(int i){if(i>=cnt) return;leds[i].off();}
	void on_to(int i){
		if(i>=cnt) return;
		this->clear();
		for(int j=0;j<=i;j++) leds[j].on();
	}
	void clear(){for(int i=0;i<cnt;i++) leds[i].off();}
};


/*
class LedMatrix{
private:
	bool* _vmem;
	const int _total;
	bool is_visible = false;
	int _x=0, _y=0; //좌상점 좌표
	void redraw(){
		for(int k=0;k<_total;k++){
			int x=_x+k%n_col, y=_y+(k/n_row);
			if (is_visible){
				(_vmem[k])? printxy(x,y,"■"):printxy(x,y,"□");
			}else {
			    printxy(x+k,y," ");
			}
		}
	}
public:
	const int n_row, n_col;
    LedMatrix(int nr, int nc):n_row(nr),n_col(nc),_total(nr*nc) {
		_vmem = new bool[_total];
		for(int k=0;k<_total;k++) _vmem[k]=false;
	}
	~LedMatrix() {delete[] _vmem;} //소멸자

};
*/

int main() {
	
	//2024/07/25: __WIN__ 네임스페이스로 이동
	//__WIN__::SetConsoleOutputCP(CP_UTF8);// 한글 출력
	//__WIN__::SetConsoleCP(CP_UTF8);	     // 한글 입력
	
	std::srand((unsigned int) std::time(NULL));
	
	//2024년02월16: millis(), micros(), delayMicroseonds()를 위한 함수
    __WIN__::QueryPerformanceFrequency(&(__WIN__::freq));//성능카운터의 주파수
    __WIN__::QueryPerformanceCounter(&(__WIN__::start));//시작 시간 기록
    
    //2024년02월16: 캐럿은 input()에서만 켬
    __WIN__::hideCaret();
    
	if (Main){
		Main();
	} else if (setup) {
		setup();
		if (loop) {
			while(true)	loop();
		} else {
			print("오류 : loop()함수가 없음.");
			return 0;
		}
	} else {
		print("오류 : Main()함수 혹은 setup(),loop()함수가 있어야 함.");
		return 0;
	}
	
if(__WIN__::hKeyThread != NULL) __WIN__::closeKeyThread();
	return 0;
}
