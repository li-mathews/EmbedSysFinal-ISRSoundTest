/*********************************************
 * Id: math1851 (Liam Mathews)
 * Class: CS 443 (Embedded Systems)
 * Date: 11/23/2023
 * Objective: Create a keyboard program without use of 
 * the tone() function that adds the ability to play chords, 
 * using and modifying some ideas found in Tone.cpp analysis.
 *********************************************/
#include <Arduino.h>

// functions used to process button presses
// and keep notes from overlapping into each Timer
bool buttonPressed();
int toneTable();
void pinPlayingReset();

// variables changed when a note is played prevents a 
// single note from being loaded into every Compare register 
int pin1Playing = 0;
int pin2Playing = 0;
int pin3Playing = 0;
int pin4Playing = 0;
int pin5Playing = 0;
int pin6Playing = 0;
int pin7Playing = 0;

// used to store the value returned from toneTable() 
// to determine which prescaler and OCRnA value to use
int outputRegisterZero = 0;
int outputRegisterOne = 0;
int outputRegisterTwo = 0;

void setup() {
  // set up Timer/Interrupt Registers
  cli();
  TCCR0A = 0; // initialize the TCCR0A and B registers to zero.
  TCCR0B = 0; 
  OCR0A = 0; // initialize Output Compare Register A for Timer0 to 0
  TIMSK0 = 0;
  TCCR0A |= (1<<WGM01); // pulse width mode CTC
  TCCR0B = (TCCR0B & 11111000) | 0b011; // set 64 prescaler to TCCR0B
  //TCCR0B = TCCR0B | (1<<CS00) | (1<<CS01);
  // same setup for each timer
  TCCR1A = 0;  
  TCCR1B = 0; 
  OCR1A = 0; 
  TCCR1B |= (1<<WGM12); 
  TIMSK1 = 0;
  TCCR1B = (TCCR1B & 11111000) | 0b011;
  //TCCR0B = TCCR0B | (1<<CS00) | (1<<CS01);
  // same setup for each timer
  TCCR2A = 0;
  TCCR2B = 0;
  OCR2A = 0;
  TCCR2A |= (1<<WGM21); // set to a 64 prescalar (even though 2 is also 8-bit, diff. prsclr than 0)
  TIMSK2 = 0;
  TCCR2B = (TCCR2B & 11111000) | 0b100;
  sei();

  // pins 9, 10, and 11 on PORTB are used to output
  // tone frequencies to the buzzer
  DDRB = DDRB | (1<<3);
  DDRB = DDRB | (1<<2);
  DDRB = DDRB | (1<<1);
  
  // pins 1-7 on PORTD are used to 
  // read in button presses on the keyboard
  DDRD = (DDRD &~(1<<7));
  DDRD = (DDRD &~(1<<6));
  DDRD = (DDRD &~(1<<5));
  DDRD = (DDRD &~(1<<4));
  DDRD = (DDRD &~(1<<3));
  DDRD = (DDRD &~(1<<2));
  DDRD = (DDRD &~(1<<1));
}

void loop() {

// detect if button is pressed
if(buttonPressed()){
  // output compare registers are used to check if a timer is 
  // currently being used, if value is zero, timer is free
  if(OCR0A == 0){
    // set interrupt enable on compare match A bit for Timer0
    // to all ISR to start
    TIMSK0 |= (1<<OCIE0A);
    outputRegisterZero = toneTable();
    // A key requires a larger prescaler, if the value returned
    // is "A", choose a different prescaler and output compare value
    if(outputRegisterZero == 9999){
      TCCR0B = (TCCR0B & 11111000) | 0b101;
      OCR0A = 16;
    }else{
      // if not A, use the value returned from toneTable()
      OCR0A = outputRegisterZero;
    }
  }else if(OCR1A == 0){
    TIMSK1 |= (1<<OCIE1A);
    outputRegisterOne = toneTable();
    if(outputRegisterOne == 9999){
      TCCR1B = (TCCR1B & 11111000) | 0b101;
      OCR1A = 16;
    }else{
      OCR1A = outputRegisterOne;
    }
  }else if(OCR2A == 0){
    TIMSK2 |= (1<<OCIE2A);
    outputRegisterTwo = toneTable();
    if(outputRegisterTwo == 9999){
      
      TCCR2B = (TCCR2B & 11111000) | 0b101;
      OCR2A = 125;
    }else{
      OCR2A = outputRegisterTwo;
    }
  }
}else{
  // set Timers to 0 to stop playing notes
  // set output compare registers to 0 to 
  // show timers are "free" again
  TIMSK0 = 0;
  OCR0A = 0;
  TIMSK1 = 0;
  OCR1A = 0;
  TIMSK2 = 0;
  OCR2A = 0;
  // set all Timer/Counter Control Register B prescalers 
  // back to 64, if the prescalers were changed to A
  TCCR0B = (TCCR0B & 11111000) | 0b011;
  TCCR1B = (TCCR1B & 11111000) | 0b011;
  TCCR2B = (TCCR2B & 11111000) | 0b100;
  // reset all "pinPlaying" variables
  pinPlayingReset(); 
}

}

// value returned to loop determines if
// any key on the board has been pressed
bool buttonPressed(){
  if((PIND & (1<<1)) == LOW){
    return true;
  }else if((PIND & (1<<2)) == LOW){
    return true;
  }else if((PIND & (1<<3)) == LOW){
    return true;
  }else if((PIND & (1<<4)) == LOW){
    return true;
  }else if((PIND & (1<<5)) == LOW){
    return true;
  }else if((PIND & (1<<6)) == LOW){
    return true;
  }else if((PIND & (1<<7)) == LOW){
    return true;
  }else{
    return false;
  }  
}

// return values calculated for 64 bit prescalers
// in the case of A, a larger prescaler is needed, so
// send 9999 back to loop 
int toneTable(){
  if(((PIND & (1<<1)) == LOW) && pin1Playing == 0){
    pin1Playing = 1;
    return 9999; // A
  }else if(((PIND & (1<<2)) == LOW) && pin2Playing == 0){
    pin2Playing = 1;
    return 252; // B
  }else if(((PIND & (1<<3)) == LOW) && pin3Playing == 0){
    pin3Playing = 1;
    return 238; // C
  }else if(((PIND & (1<<4)) == LOW) && pin4Playing == 0){
    pin4Playing = 1;
    return 211; // D
  }else if(((PIND & (1<<5)) == LOW) && pin5Playing == 0){
    pin5Playing = 1;
    return 188; // E
  }else if(((PIND & (1<<6)) == LOW) && pin6Playing == 0){
    pin6Playing = 1;
    return 178; // F
  }else if(((PIND & (1<<7)) == LOW) && pin7Playing == 0){
    pin7Playing = 1;
    return 158; // G
  }else{
    return 0;
  }  
}

// all keys that were pressed are now able
// to be played again 
void pinPlayingReset(){
  pin1Playing = 0;
  pin2Playing = 0;
  pin3Playing = 0;
  pin4Playing = 0;
  pin5Playing = 0;
  pin6Playing = 0;
  pin7Playing = 0; 
}

// use ISR to toggle pins 9, 10, 11 ON/OFF
// to generate square wave PWM
ISR(TIMER0_COMPA_vect){
  //toggle selected bit back and forth using XOR 
  PORTB = PORTB ^ (1<<3); 
}

ISR(TIMER1_COMPA_vect){
  PORTB = PORTB ^ (1<<2);
}

ISR(TIMER2_COMPA_vect){
  PORTB = PORTB ^ (1<<1);
}

