#include <Wire.h>      
#include <Adafruit_GFX.h>      
#include <Adafruit_SSD1306.h> 

#define SCREEN_WIDTH 128      
#define SCREEN_HEIGHT 64      
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);      

const int SW_pin = 2; // digital pin connected to switch output
const int X_pin = 0; // analog pin connected to X output
const int Y_pin = 1; // analog pin connected to Y output

int select_num = 1;
int select_temp = 1;
int pos = 0;
int pos_temp = 0;

bool stick_centered = true;
bool selecting = false;
bool selecting_2 = false;

bool _A3 = 0;
bool _A2 = 0;
bool _A1 = 0;
bool _A0 = 0;

bool _B3 = 0;
bool _B2 = 0;
bool _B1 = 0;
bool _B0 = 0;

bool _R0 = 0;
bool _R1 = 0;
bool _R2 = 0;
bool _R3 = 0;

bool Cout = 0;
bool C3 = 0;

bool not_has_occurred = 0;

void selectscreen(int select = 0){     
	display.clearDisplay();   
	display.setTextSize(2);      
	display.setTextColor(WHITE);      
	display.setCursor(0, 0);      
	display.println(" Functions"); 
	display.setCursor(0, 16);      
	display.println(" Add ");   
	display.setCursor(0, 32);      
	display.println(" Subtract ");   
	display.setCursor(0, 48);      
	display.println(" AND ");        
	display.display(); 
	 
	if (select == 1){
		display.clearDisplay();
		display.setTextColor(BLACK, WHITE);  
		display.setCursor(0, 16);      
		display.println(" Add ");
		display.setTextColor(WHITE);
		display.setCursor(0, 0);      
		display.println(" Functions");   
		display.setCursor(0, 32);      
		display.println(" Subtract ");   
		display.setCursor(0, 48);      
		display.println(" AND "); 
		display.display();
	}
	if (select == 2){
		display.setTextColor(BLACK, WHITE); 
		display.setCursor(0, 32);      
		display.println(" Subtract ");
		display.setTextColor(WHITE);    
		display.setCursor(0, 0);      
		display.println(" Functions");   
		display.setCursor(0, 16);      
		display.println(" Add ");   
		display.setCursor(0, 48);      
		display.println(" AND "); 
		display.display();
	} 
	if (select == 3){
		display.setTextColor(BLACK, WHITE); 
		display.setCursor(0, 48);      
		display.println(" AND "); 
		display.setTextColor(WHITE); 
		display.setCursor(0, 0);      
		display.println(" Functions");
		display.setCursor(0, 16);      
		display.println(" Add ");    
		display.setCursor(0, 32);      
		display.println(" Subtract ");   
		display.display();
	}
}

void screenmove(){
	int y_level = analogRead(Y_pin);

	if (select_num != select_temp){
		selectscreen(select_num);
		select_temp = select_num;
	}

	if (y_level > 750 || y_level < 300){
		if (stick_centered){
			if (y_level > 750){
				select_num++;
				if (4 == select_num) select_num = 1;
			}
			else{
				select_num--;
				if (0 == select_num) select_num = 3;
			}
			stick_centered = false;
		}
	}
	else if (y_level > 400 && y_level < 650){
		stick_centered = true;
	}
}

void selectiondisplay(){
	display.clearDisplay();
	display.setTextColor(WHITE);
	display.setCursor(0, 0);
	if (select_num == 1) display.print("Add ");
	if (select_num == 2) display.print("Subtract ");
	if (select_num == 3) display.print("AND ");
	//A
	display.setCursor(0, 16);
	display.print("A:");
	display.setCursor(0, 32);
	display.print(_A3); display.print(_A2); display.print(_A1); display.print(_A0);
	//up arrow
	if (0 == pos) display.fillTriangle(1, 53, 5, 49, 9, 53, WHITE);
	if (1 == pos) display.fillTriangle(12, 53, 16, 49, 20, 53, WHITE);
	if (2 == pos) display.fillTriangle(24, 53, 28, 49, 32, 53, WHITE);
	if (3 == pos) display.fillTriangle(36, 53, 40, 49, 44, 53, WHITE);

	//B
	display.setCursor(64, 16);
	display.print("B:");
	display.setCursor(64, 32);
	display.print(_B3); display.print(_B2); display.print(_B1); display.print(_B0);
	if (4 == pos) display.fillTriangle(65, 53, 69, 49, 73, 53, WHITE);
	if (5 == pos) display.fillTriangle(76, 53, 80, 49, 84, 53, WHITE);
	if (6 == pos) display.fillTriangle(88, 53, 92, 49, 96, 53, WHITE);
	if (7 == pos) display.fillTriangle(100, 53, 104, 49, 108, 53, WHITE);

	display.display();
			
	
}

void changepos(){
	int x_level = analogRead(X_pin);
	int y_level = analogRead(Y_pin);

	if (y_level > 750 || y_level < 300){
		if (stick_centered){
			if (pos == 0) _A3 = !_A3;
			if (pos == 1) _A2 = !_A2;
			if (pos == 2) _A1 = !_A1;
			if (pos == 3) _A0 = !_A0;
			if (pos == 4) _B3 = !_B3;
			if (pos == 5) _B2 = !_B2;
			if (pos == 6) _B1 = !_B1;
			if (pos == 7) _B0 = !_B0;
			stick_centered = false;
		}
	}
	else if (x_level > 750 || x_level < 300){
		if (stick_centered){
			if(x_level > 750) pos++;
			else pos--;
		if (pos < 0) pos = 7;
		if (pos > 7) pos = 0;
			stick_centered = false;
		}
	}
	else if (y_level > 400 && y_level < 650 && x_level > 400 && x_level < 650){
		stick_centered = true;
	}
}

void NOT(){
	_B0 = !_B0;
	_B1 = !_B1;
	_B2 = !_B2;
	_B3 = !_B3;
}

bool fulladder(bool& R, bool A, bool B, bool Cin){
	R = (A ^ B) ^ Cin;
	Cout = ((A ^ B) && Cin) || (A && B);
	return Cout;
}

void add(bool Cin = 0){
	Cin = fulladder(_R0, _A0, _B0, Cin);
	Cin = fulladder(_R1, _A1, _B1, Cin);
	Cin = fulladder(_R2, _A2, _B2, Cin);
	C3 = Cin;
	Cout = fulladder(_R3, _A3, _B3, Cin);
}

void subtract(){
	if (!not_has_occurred){
		NOT();
		not_has_occurred = true;
	}
	add(1);
}

void AND(){
	if (_A0 && _B0) _R0 = true;
	if (_A1 && _B1) _R1 = true;
	if (_A2 && _B2) _R2 = true;
	if (_A3 && _B3) _R3 = true;
}

void mux(){
		if (select_num == 1) add();
		if (select_num == 2) subtract();
		if (select_num == 3) AND();
}

void displayresult(){
	display.clearDisplay();
	display.setCursor(0, 0);
	display.setTextColor(WHITE);
	display.print("Results");
	display.setCursor(0, 16);
	display.print(_R3); display.print(_R2); display.print(_R1); display.print(_R0);

	display.setCursor(0, 32);
	if (select_num != 3){
		display.print("Cout:"); display.print(Cout);
		display.setCursor(0, 48);
		display.print("OVF:"); display.print(C3^Cout);
	}

	display.display();
}

void wait_till_SW_PIN_is_High(){
	while (digitalRead(SW_pin) == LOW){
		delay(100);
	}
	return; 
}

void reset(){
	selecting = false;
	selecting_2 = false;
	not_has_occurred = false;
	Cout = 0;
	C3 = 0;
	_A3 = 0; _A2 = 0; _A1 = 0; _A0 = 0;
	_B3 = 0; _B2 = 0; _B1 = 0; _B0 = 0;
	_R3 = 0; _R2 = 0; _R1 = 0; _R0 = 0;
	select_num = 1;
	select_temp = 1;
	pos = 0;
	selectscreen(1); 
}

void setup() {      
	 display.begin(SSD1306_SWITCHCAPVCC, 0x3C);      
	 selectscreen(1);     
	 
	 pinMode(SW_pin, INPUT);
	 digitalWrite(SW_pin, HIGH);
	 Serial.begin(9600);
}   

void loop() {
	if (digitalRead(SW_pin) == LOW) selecting = true; 

	if (!selecting){ 
		screenmove();
	}
	else if (selecting && !selecting_2){
		wait_till_SW_PIN_is_High();
		selectiondisplay();
		changepos();
		if (digitalRead(SW_pin) == LOW){ 
			selecting_2 = true;
			wait_till_SW_PIN_is_High();
		} 
	}

	if (selecting_2){
		mux();
		displayresult();
		if (digitalRead(SW_pin) == LOW){
			wait_till_SW_PIN_is_High();
			reset();		
		} 
	}
} 
