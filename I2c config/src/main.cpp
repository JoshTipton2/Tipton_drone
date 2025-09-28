int x = 0;
void setup() {
  // put your setup code here, to run once:
  DDRD |= B11111000; // Turn D7 PIN to output
  PORTD = 0x00; // set all pins to off
  sei();
}

void loop() {
        int add = 0x68;
        int r_w = 1;
        start(add,r_w);
        x=1; // switch to case #1
}

// put function definitions here:
void start(int address, int read_write){
    TWCR |= B10100100; // set only these bits TWINT, TWSTA, TWEN page 185 which signals a start condition
    //TWEN enables 2 wire communication (two wire enable)
    //TWSTA Is utilized to transmit the start condition (two wire start bit)
    //TWINT clears the TWINT flag (two wire interupt bit)
    if (TWSR == 0x08){ // once the start condition has been written
        PORTD |= B10000000; // turn on a light by setting the pin to high.
        //delay(1000);
    }
    else {
        return;
    }
    address = address<<1; // bit shift by 1 making the correct 7 bit slave address
    TWDR = address; // this uploads the address and the read or write bit
    TWCR |= 10000101; // write only TWINT and TWEN // Actually added enabling the TWI interupt
}

ISR(TWI_vect){
  PORTD |= B01000000; 
   if(TWSR == 0x38){
        PORTD |= B00100000;
    }else if(TWSR == 0x40){
        PORTD |= B00010000;
    }
    else if (TWSR == 0x48){
        PORTD |= B00001000;
    }
    else{
      //PORTD =0x00;
    }
    delay(1000);
}
