/**
 * Moving Average Filters - Test File
 * 
 * Description:
 *   Test file for evaluating the performance of Simple Moving Average (SMA) 
 *   and Exponential Moving Average (EWMA) filters on Arduino Uno (ATmega328P).
 *
 * Author: xLowZ, EE
 * Date:   2025-03-17
 * Version: 1.0
 * Board:  Arduino Uno (ATmega328P)
 * IDE:    Arduino IDE 2.3.3
 *
 */

// =================================================================
//  =--- Defines / Macros ---=   
// =================================================================
#define BUFF_LEN 80
#define FP_ALPHA 0.5f // Equivalent to gAlpha = 128 in the integer-based EWMA
// #define PLOT
// #define VALS
#define TESTS
#define CLOCK_CYCLE ( 62.5E-3f ) // 62.5 ns converted to us


// =================================================================
//  =--- Includes ---=   
// =================================================================
#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/sleep.h>
#include <avr/power.h>
#include <math.h>
#include "sma_filter.h"
#include "ewma_filter.h"
#include "sma_fnc.h"
#include "ewma_fnc.h"


// =================================================================
//  =--- Constants / Global Variables ---=   
// =================================================================
char gStringBuffer[ BUFF_LEN ];
constexpr uint8_t  LED_PIN    { 5 }; // Built-in PORTB
constexpr uint8_t  gAnalogIn  { 0 }; // PC0 -> PORTC bit 0 (pin 14 on Arduino Uno [A0])
volatile  uint8_t  gDutyCycle { 128 }; 
// Tests Variables
volatile  uint16_t gAdcRead { };
constexpr uint16_t READS    { 1 };   // Filter Updates
constexpr uint8_t  gAlpha   { 128 }; // EWMA smoothing factor (0-255)
constexpr uint16_t gTests   { 1 };   // Number of times to execute each filter test


// =================================================================
//  =--- Functions Prototypes ---=   
// =================================================================
void adcInit    (uint8_t channel);
void SMAST      (void);
void EWMAST     (void);
void soloSMA    (void);
void soloEWMA   (void);
void floatEWMA  (void);
void cpuSleep   (void);
void warmUpMCU  (void);
void timer2Init (void);
void pwmAdjust  (volatile uint8_t& duty, uint16_t analogValue);

// =================================================================
//  =--- Interrupts ---=   
// =================================================================
ISR(ADC_vect)  
{
  // Read the ADC Data Register (ADCL + ADCH) [Atmel Datasheet pag. 219]
  gAdcRead = ADC;  // When an ADC conversion is complete, the result is found in these two registers.

} // end ADC_vect ISR

ISR(TIMER2_OVF_vect) 
{
  // Software PWM
  static boolean pwmState{ 0 };

  if(pwmState) 
  {
    // Reloads TCNT2 with gDutyCycle, 
    //  turning the LED off for the remaining period.
    TCNT2 = gDutyCycle;
    PORTB &= ~(1 << LED_PIN);  
    pwmState = 0;
  } 
  else 
  {
    // Reloads TCNT2 with 255 - gDutyCycle, 
    //  keeping the LED on for a duration proportional to gDutyCycle
    TCNT2 = 255 - gDutyCycle;
    PORTB |= (1 << LED_PIN);   
    pwmState = 1;
  } 

} // end TIMER2_OVF_vect

// =================================================================
//  =--- Setup Function ---=   
void setup() 
{
  Serial.begin(115200);

  delay(10);

  Serial.println(F("Config Init\n\r"));

  cli();                            // Disable interrupts while config

  DDRC  &= ~(1 << gAnalogIn);       // A0 -> Input
  PORTC &= ~(1 << gAnalogIn);       // No internal pull-up

  DDRB  |= (1 << LED_PIN);          // PB5 -> Output
  PORTB |= (1 << LED_PIN);          // High on PB5

  adcInit(gAnalogIn);

  #ifndef TESTS        
    timer2Init();
  #endif  

  sei();                            // Interupts on

  Serial.println(F("Config End\n\r"));
  
  #ifdef TESTS
    warmUpMCU();
  #endif

} // end setup

// =================================================================
//  =--- Loop Function ---=   
void loop() 
{
  #ifdef VALS
    uint16_t smaf{SMA_Filter(gAdcRead)};
    uint16_t ewma{EWMA_Filter(gAdcRead, gAlpha)};

    Serial.print(F("Original Value: "));
    Serial.print(gAdcRead);
    Serial.print(F(" | SMA: "));
    Serial.print(smaf);
    Serial.print(F(" | EWMA: "));
    Serial.println(ewma);

    gDutyCycle = ewma;

    pwmAdjust(gDutyCycle, gAdcRead);

    delay(20);

  #endif  

  #ifdef PLOT
    uint16_t smaf{SMA_Filter(gAdcRead)};
    uint16_t ewma{EWMA_Filter(gAdcRead, gAlpha)};

    Serial.print(gAdcRead);
    Serial.print(F(" "));
    Serial.print(smaf);
    Serial.print(F(" "));
    Serial.println(ewma);

    pwmAdjust(gDutyCycle, smaf);

    delay(20);

  #endif  

  #ifdef TESTS
    for(int i{0}; i < gTests; ++i)
    {
      Serial.println(F("Starting SMAST"));
      SMAST();
      Serial.println(F("\nStarting EWMAST"));
      EWMAST();
      Serial.println(F("\nStarting soloSMA"));
      soloSMA();
      Serial.println(F("\nStarting soloEWMA"));
      soloEWMA();
      Serial.println(F("\nStarting floatEWMA"));
      floatEWMA();
    }
    
    Serial.println(F("\n\rTests Ended. Entering Sleep Mode"));
    cpuSleep();

  #endif

} // end loop

// =================================================================
//  =--- ADC Init Function ---=   
void adcInit(uint8_t channel)
{
  // ADC Multiplexer Selection Register (Atmel Datasheet pag. 217)
  ADMUX = (1 << REFS0) |    // Ref = AVcc (5V  || 3.3V)
          // Ex: channel = 0 -> 0 & 1111 = 0000 = ADC0 selected
          // channel = 3 = 0000 0011 & 1111-> 0011 = ADC3 selected
          // [Datasheet pag. 217-218]
          (channel & 0x0F);  // Deal only with the first 4 bits for channel config (Bits 3:0 – MUX3:0: Analog Channel Selection Bits)

  // ADCSRA – ADC Control and Status Register A (Atmel Datasheet pag. 218)
  // Enables ADC, turn on interrupt and set prescaler to 128 (16 MHz → 125 kHz) 
  ADCSRA =  (1 << ADEN)  |   // ADEN: ADC Enable -> Writing this bit to one enables the ADC (bit 7)
            (1 << ADATE) |   // Free Runing Mode (pag. 218 and 220) ->  ADCSRB bits are default for Free Runing
            (1 << ADIE)  |   // ADIE: ADC Interrupt Enable
            (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0); // Prescaler 128 (Atmel Datasheet pag. 219)

  // ADCSRB &= ~((1 << ADTS2) | (1 << ADTS1) | (1 << ADTS0)); // ADCSRB bits are default for Free Runing

  ADCSRA |= (1 << ADSC); // Initialize first ADC conversion

  // Serial.println(ADCSRA, BIN);

} // end adcInit

// =================================================================
//  =--- SMA Struct Test ---=   
void SMAST(void)
{
  SMA_Filter_t* smaFilter = SMAF_Create();
  volatile uint16_t temp{};

  // start timer
  int32_t startTime{ micros() };

  for(int i{0}; i < READS; ++i)
  {
    SMAF_Update(smaFilter, gAdcRead);
    temp = SMAF_GetValue(smaFilter);
  }

  // end timer
  int32_t totalTime{ micros() - startTime };

  sprintf(gStringBuffer, "\nSMA Filter Struct Total time = %dus, Clocks ~= %ld\n\r", totalTime/READS, (int32_t)((0.5 + (float)totalTime/(float)CLOCK_CYCLE)/READS));
  Serial.write(gStringBuffer);

  SMAF_Release(&smaFilter);

} // end SMAST

// =================================================================
//  =--- EWMA Struct Test ---=  
void EWMAST(void)
{
  EWMA_Filter_t* ewmaFilter = EWMA_Create(gAlpha);
  volatile uint16_t temp{};

  // start timer
  int32_t startTime{ micros() };

  for(int i{0}; i < READS; ++i)
  {
    EWMA_Update(ewmaFilter, gAdcRead);
    temp = EWMA_GetValue(ewmaFilter);
  }

  // end timer
  int32_t totalTime{ micros() - startTime };

  sprintf(gStringBuffer, "\nEwma Filter Struct Total time = %dus, Clocks ~= %ld\n\r", totalTime/READS, (int32_t)((0.5 + (float)totalTime/(float)CLOCK_CYCLE)/READS));
  Serial.write(gStringBuffer);

  EWMA_Release(&ewmaFilter);

} // end EWMAST

// =================================================================
//  =--- SMA Single Test ---=  
void soloSMA(void)
{
  volatile uint16_t temp{};

  // start timer
  int32_t startTime{ micros() };

  for(int i{0}; i < READS; ++i)
    temp = SMA_Filter(gAdcRead);

  // end timer
  int32_t totalTime{ micros() - startTime };

  sprintf(gStringBuffer, "\nSMA FNC Total time = %dus, Clocks ~= %ld\n\r", totalTime/READS, (int32_t)((0.5 + (float)totalTime/(float)CLOCK_CYCLE)/READS));
  Serial.write(gStringBuffer);

} // end soloSMA

// =================================================================
//  =--- EWMA Single Test ---=  
void soloEWMA(void)
{
  volatile uint16_t temp{};

  // start timer
  int32_t startTime{ micros() };

  for(int i{0}; i < READS; ++i)
    temp = EWMA_Filter(gAdcRead, gAlpha);

  // end timer
  int32_t totalTime{ micros() - startTime };

  sprintf(gStringBuffer, "\nINTEGER EWMA FNC Total time = %dus, Clocks ~= %ld\n\r", totalTime/READS, (int32_t)((0.5 + (float)totalTime/(float)CLOCK_CYCLE)/READS));
  Serial.write(gStringBuffer);

} // end soloEWMA

// =================================================================
//  =--- EWMA Float Test ---=  
void floatEWMA(void)
{
  volatile uint16_t filteredValue{gAdcRead};

  // start timer
  int32_t startTime{ micros() };

  for(int i{0}; i < READS; ++i)
    filteredValue = (uint16_t)(FP_ALPHA * gAdcRead + (1 - FP_ALPHA) * filteredValue);

  // end timer
  int32_t totalTime{ micros() - startTime };

  sprintf(gStringBuffer, "\nFLOAT EWMA FNC Total time = %dus, Clocks ~= %ld\n\r", totalTime/READS, (int32_t)((0.5 + (float)totalTime/(float)CLOCK_CYCLE)/READS));
  Serial.write(gStringBuffer);

} // end floatEWMA

// =================================================================
//  =--- CPU Sleep Function ---=  
void cpuSleep(void)
{
  // Datasheet pag. 36 - 38
  power_adc_disable();
  
  PORTB  &= ~(1 << LED_PIN); // Turn Off Led Built-in

  // Datasheet pag. 34 
  set_sleep_mode(SLEEP_MODE_PWR_DOWN);
  sleep_enable();
  Serial.flush();
  sleep_cpu();

} // end cpuSleep

// =================================================================
//  =--- CPU Warm-Up Function ---=  
void warmUpMCU()
{
  Serial.println(F("Starting MCU Warm-Up...\n"));

  volatile float testCalc{ 0 };

  for(int i {0}; i < 2000; ++i) 
    testCalc += sin(i * 0.01);  

  delay(500);  

  Serial.println(F("Warm-Up Complete. Proceeding with Initialization.\n"));

} // end warmUpMCU

// =================================================================
//  =--- Timer2 Init Function ---=  
void timer2Init(void)
{
  // Datasheet pag. 127
  TCCR2A = 0x00;        // Normal port operation (default: all 0)

  // Atmel datashet pag. 130 - 131       
  TCCR2B = (1 << CS20) | (1 << CS21); // = 0x03 -> 1:32 prescaler

  // Pag. 132
  TIMSK2 = (1 << TOIE2); // 0x01 ->  TOIE2: Timer/Counter2 Overflow Interrupt Enable

} // end timer2Init

// =================================================================
//  =--- PWM Adjust Function ---=  
void pwmAdjust(volatile uint8_t& duty, uint16_t adcValue)
{
  if(adcValue > 554 || adcValue < 470)
    duty = adcValue >> 2;  // 10 to 8 bits
  else 
    duty = 128;  

} // end pwmAdjust
