#define button 22
#define L1 30
#define L2 31
#define L3 32
#define L4 33
#define L5 34
#define L6 35
#define L7 36
#define L8 37
#define L9 38
#define L10 39
#define L11 40
#define L12 41
#define L13 42
#define L14 43
#define L15 44
#define L16 45

// 2. 為了方便用迴圈控制，還是要把 #define 的接腳放進陣列
int leds[] = {L1, L2, L3, L4, L5, L6, L7, L8, L9, L10, L11, L12, L13, L14, L15, L16};

int mode = 0;
bool lastBtn = LOW;     // 因為你說按下為 1 (HIGH)，所以預設是 LOW
unsigned long timer = 0;
int step = 0;

void setup() {
  pinMode(button, INPUT); // 按下為 1 的電路接法
  
  // 用迴圈一次設定 16 顆燈
  for (int i = 0; i < 16; i++) {
    pinMode(leds[i], OUTPUT);
  }
}

void loop() {
  bool currentBtn = digitalRead(button);

  // 偵測按下瞬間 (從 0 變 1)
  if (currentBtn == HIGH && lastBtn == LOW) {
    delay(50); // 防彈跳
    mode++;
    if (mode > 3) mode = 0; // 循環模式：0=全滅, 1=全亮, 2=霹靂燈 3=中間
    clearAll(); // 切換模式時先關燈
    step = 0;
  }
  lastBtn = currentBtn;

  // 執行模式
  if (mode == 1) {
    for (int i = 0; i < 16; i++) digitalWrite(leds[i], HIGH);
  } 
  else if (mode == 2) {
    knightRider(); // 執行霹靂燈
  } 
  else if (mode == 3) {
    mid();//中間
  } 
  else {
    clearAll();    // 全滅
  }
}

void clearAll() {
  for (int i = 0; i < 16; i++) digitalWrite(leds[i], LOW);
}

void knightRider() {
  // 左右來回的順序索引
  int path[] = {0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,14,13,12,11,10,9,8,7,6,5,4,3,2,1};
  if (millis() - timer > 100) {
    timer = millis();
    clearAll();
    digitalWrite(leds[path[step]], HIGH);
    step = (step + 1) % 30; 
  }
}
  void mid() {
  // 定義步序：0->1->2->3->4->5->6->7 (最外) ->6->5->4->3->2->1 (回到中心前)
  // 總共 14 個步驟
  static const int midPath[] = {0, 1, 2, 3, 4, 5, 6, 7, 6, 5, 4, 3, 2, 1};
  
  if (millis() - timer > 100) {
    timer = millis();
    clearAll();
    
    int s = midPath[step]; // 取得當前的擴散程度（0 是最中間，7 是最兩端）
    
    // 計算左右兩邊對稱的燈
    int left = 7 - s;
    int right = 8 + s;
    
    digitalWrite(leds[left], HIGH);
    digitalWrite(leds[right], HIGH);
    
    // 這裡要用 % 14，因為 midPath 陣列有 14 個數字
    step = (step + 1) % 14; 
  }
}
