#include <LiquidCrystal.h> //LCD
#include <SimpleKalmanFilter.h> //Lọc nhiễu
#include <math.h> //Lấy hàm mũ
SimpleKalmanFilter filter(3,3,0.001); //Khai báo bộ lọc

LiquidCrystal lcd(5, 6, 7, 8, 9, 10, 11);

void setup() //Khai báo
{
  lcd.begin(16, 2);
  pinMode(A0, INPUT);
  pinMode(A1, INPUT);
  Serial.begin(9600);
}

//Hệ số để chuyển đổi - sử dụng curve fitting của matlab
float  p1 =  -2.205e-08,
       p2 =   0.0001837,
       p3 =     -0.2082,
       p4 =       70.69;
void loop()
{
  //Đọc dữ liệu, kết hợp với lọc nhiễu
  float ADC2Average, ADC2Total=0, ADC1Total=0, ADC1Average;
  float ADC1Value, ADC2Value;
  for(int i=0; i<1000;i++){
    ADC1Value = filter.updateEstimate(analogRead(A0));
    ADC1Total+=ADC1Value;
    ADC2Value = filter.updateEstimate(analogRead(A1));
    ADC2Total+=ADC2Value;
  }
  ADC2Average=ADC2Total/1000;
  ADC1Average=ADC1Total/1000;
  float ADCFiltered=ADC1Average+ADC2Average;

  //Chuyển thành nhiệt độ từ điện áp
  float temp_init=p1*pow(ADCFiltered, 3)+p2*pow(ADCFiltered, 2)+p3*pow(ADCFiltered, 1)+p4;

  //Viết kết quả ra màn hình
  lcd.setCursor(0, 0);
  //lcd.print("ADC Total: ");
  lcd.print("Temperature in C");
  lcd.setCursor(0, 1);
  //lcd.print(ADCFiltered);
  lcd.print(temp_init);
  delay(2000);
  lcd.clear();

  //Debug (optional)
  Serial.print("Total:");
  Serial.println(ADCFiltered);
  Serial.print("Temperature: ");
  Serial.println(temp_init);
}