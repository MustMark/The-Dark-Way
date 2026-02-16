#include "ST7735_TEE.h"
#define MaxEnemy 3

TEE_ST7735 lcd(9, 10, 11, 12, 13);

const byte PIN_ANALOG_X = 0;
const byte PIN_ANALOG_Y = 1;
const byte PIN_A = 2;
const byte PIN_B = 3;
const byte PIN_C = 4; 
const byte PIN_D = 5;
const byte PIN_E = 6;
const byte PIN_F = 7;
const byte PIN_K = 8;

int player, player_x = 64, player_y = 64, food_x, food_y, score = 0, high_score = 0, life = 3, life_delay = 0, gameover_count = 0;
float enemy_x[MaxEnemy], enemy_y[MaxEnemy], skill1_delay = 10, skill2_delay = 10, stop_delay = 0;
char move, show_score[5], show_high_score[5];
bool stop_enemy = 0, high_score_active = 0;

void setup(){

  randomSeed(analogRead(A0));

  lcd.init(lcd.HORIZONTAL);
  lcd.init(lcd.VERTICAL);

  pinMode(PIN_A, INPUT);
  digitalWrite(PIN_A, HIGH);

  pinMode(PIN_B, INPUT);
  digitalWrite(PIN_B, HIGH);

  pinMode(PIN_C, INPUT);
  digitalWrite(PIN_C, HIGH);

  pinMode(PIN_D, INPUT);
  digitalWrite(PIN_D, HIGH);

  pinMode(PIN_E, INPUT);
  digitalWrite(PIN_E, HIGH);
 
  pinMode(PIN_F, INPUT);
  digitalWrite(PIN_F, HIGH);
 
  pinMode(PIN_K, INPUT);
  digitalWrite(PIN_K, HIGH);

  lcd.fillScreen(BLACK);
  lcd.Printstr(player_x,player_y,(char*)".",WHITE);

  food_x = random(7,111);
  food_y = random(11,115);

  for(int i=0 ; i<MaxEnemy ; i++){

    enemy_x[i] = random(7,111);
    enemy_y[i] = random(11,115);
  }

  lcd.Printstr(food_x,food_y,(char*)"o",YELLOW);

  lcd.drawString(10, 8, "LIFE", WHITE, 1);
  lcd.drawString(10, 135, "SCORE : ", WHITE, 1);
  lcd.drawString(10, 145, "HIGHSCORE :", WHITE, 1);  

  Serial.begin(9600);
}

void player_move(){

  if(move == 'U'){
    
    lcd.Printstr(player_x,player_y,(char*)".",BLACK);
    player_y -= 2;
    lcd.Printstr(player_x,player_y,(char*)".",WHITE);
  }
  else if(move == 'R'){

    lcd.Printstr(player_x,player_y,(char*)".",BLACK);
    player_x += 2;
    lcd.Printstr(player_x,player_y,(char*)".",WHITE);
  }
  else if(move == 'D'){

    lcd.Printstr(player_x,player_y,(char*)".",BLACK);
    player_y += 2;
    lcd.Printstr(player_x,player_y,(char*)".",WHITE);
  }
  else if(move == 'L'){

    lcd.Printstr(player_x,player_y,(char*)".",BLACK);
    player_x -= 2;
    lcd.Printstr(player_x,player_y,(char*)".",WHITE);
  }
}

void check_food(){

  if(abs(player_x - food_x) < 5 && abs(player_y - food_y) < 5){

    lcd.Printstr(food_x,food_y,(char*)"o",BLACK);

    food_x = random(7,111);
    food_y = random(11,115);
    
    score++;
    lcd.drawString(55, 135, show_score, BLACK, 1);

    for(int i=0 ; i<MaxEnemy ; i++){
    
    lcd.Printstr(enemy_x[i],enemy_y[i],(char*)"o",BLACK);

    enemy_x[i] = random(7,111);
    enemy_y[i] = random(11,115);
    }
  }
}

void check_score(){

  if(score > high_score){

    lcd.drawString(80, 145, show_high_score, BLACK, 1);
    high_score = score;
    high_score_active = 1;
  }
}

void draw_food(){

  lcd.Printstr(food_x,food_y,(char*)"o",YELLOW);
}

void check_enemy(){

  for(int i=0 ; i<MaxEnemy ; i++){

    if(abs(player_x - enemy_x[i]) < 4 && abs(player_y - enemy_y[i]) < 4){

    lcd.Printstr(enemy_x[i],enemy_y[i],(char*)"o",BLACK);

    enemy_x[i] = random(7,111);
    enemy_y[i] = random(11,115);

    life--;
    }
  }
}

void enemy_move(){

  for(int i=0 ; i<MaxEnemy ; i++){
  lcd.Printstr(enemy_x[i],enemy_y[i],(char*)"o",BLACK);

  float tpx = player_x,tpy = player_y,tex = enemy_x[i],tey = enemy_y[i];
  float dis = sqrt((tpx - tex) * (tpx - tex) + (tpy - tey) * (tpy - tey));
  float nex = (tpx - tex) / dis,ney = (tpy - tey) / dis;

  enemy_x[i] += nex*1.25;
  enemy_y[i] += ney*1.25;

  lcd.Printstr(enemy_x[i],enemy_y[i],(char*)"o",RED);
  }
}

void check_square(){

  if(player_x < 7 || player_x > 111 || player_y < 11 || player_y > 115){

    life = 0;
  }
}

void draw_score(){

    sprintf(show_score,"%d",score);
    lcd.drawString(55, 135, show_score, WHITE, 1);
    sprintf(show_high_score,"%d",high_score);
    lcd.drawString(80, 145, show_high_score, WHITE, 1);
}

void draw_skill(){

    if(skill1_delay >=10){

      lcd.fillRect(108,132,4,4,YELLOW);
    }

    if(skill2_delay >=10){

      lcd.fillRect(116,132,4,4,BLUE);
    }
}
void loop(){
  
  if(life > 0){

    if(analogRead(PIN_ANALOG_Y) > 600){
      
      move = 'U';
    }
    if(analogRead(PIN_ANALOG_X) > 600){

      move = 'R';
    }
    if(analogRead(PIN_ANALOG_Y) == 0){

      move = 'D';
    }
    if(analogRead(PIN_ANALOG_X) == 0){

      move = 'L';
    }
    if(digitalRead(PIN_A) == LOW && skill1_delay >= 10 || digitalRead(PIN_C) == LOW && skill1_delay >= 10){

      lcd.fillRect(108,132,4,4,BLACK);

      skill1_delay = 0;

      lcd.Printstr(food_x,food_y,(char*)"o",BLACK);

      food_x = random(7,111);
      food_y = random(11,115);
    }
    if(digitalRead(PIN_B) == LOW && skill2_delay >= 10 || digitalRead(PIN_D) == LOW && skill2_delay >= 10){

      lcd.fillRect(116,132,4,4,BLACK);

      skill2_delay = 0;

      stop_enemy = 1;
    }
    
    lcd.drawRect(10,20,110,110,RED);

    player_move();
    check_food();
    check_score();
    check_enemy();
    check_square();
    draw_food();
    draw_score();
    draw_skill();

    if(stop_enemy == 0){

      enemy_move();
    }
    if(stop_enemy == 1){

      stop_delay += 0.8;

      if(stop_delay > 10){

        stop_delay = 0;
        stop_enemy = 0;
      }
    }

    for(int i=0,life_x=40 ; i<life ; i++){

      lcd.fillRect(life_x,8,16,8,GREEN);
      life_x += 20;
    }

    if(life_delay>3){

      lcd.fillRect(40,8,56,8,BLACK);
      life_delay=0;
    }

    life_delay++;
    skill1_delay += 0.1;
    skill2_delay += 0.1;

  }
  else{

    if(gameover_count == 0 ){

      lcd.drawRect(10,20,110,110,RED);
      lcd.fillRect(40,8,56,8,BLACK);
      lcd.fillRect(108,132,12,4,BLACK);
      lcd.fillRect(11,21,108,108,BLACK);

      gameover_count++;
    }

    lcd.drawString(20, 64, "GAMEOVER", RED, 2);
    lcd.drawString(45, 84, "Press", WHITE, 1);
    lcd.drawString(30, 94, "to try again", WHITE, 1);
    lcd.fillRect(80,84,6,6,YELLOW);

    if(high_score_active == 1 ){

      lcd.drawString(15, 106, "New High Score!!!", GREEN, 1);
    }
    
    if(digitalRead(PIN_A) == LOW || digitalRead(PIN_C) == LOW){
      
      high_score_active = 0;
      gameover_count = 0;
      move = 'X';
      player_x = 64,player_y = 64,skill1_delay=10,skill2_delay=10,stop_delay=0;

      lcd.fillRect(11,21,108,108,BLACK);
      lcd.drawString(55, 135, show_score, BLACK, 1);
      lcd.Printstr(player_x,player_y,(char*)".",WHITE);

      food_x = random(7,111);
      food_y = random(11,115);

      for(int i=0 ; i<MaxEnemy ; i++){

        enemy_x[i] = random(7,111);
        enemy_y[i] = random(11,115);
      }

      lcd.Printstr(food_x,food_y,(char*)"o",YELLOW);

      score = 0;
      life = 3;
    }
  }
}