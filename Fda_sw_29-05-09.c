#if defined(__PCM__)
#include <16F877A.h>
#device adc = 8
#use delay(clock=4000000)
#fuses XT,NOWDT,NOPROTECT,NOLVP,DEBUG,PUT,NOBROWNOUT,NOCPD,NOWRT
#define button pin_B0
#define ig1 pin_B1
#define ig2 pin_B2
#define start_rotation pin_C5
#define led_start pin_C0
#priority int_ext, int_ccp2                                                     //Botao ext tem prioridade em relacao ao ccp2
#include <lcd.c>
#use standard_io (A)
#use standard_io (B)
#use standard_io (C)
#use standard_io (D)
#use standard_io (E)


//-------------------------------------------------------------------------------------------------------------------

signed int32  tempoalta , tempobaixa , periodo , borda_de_descida , borda_de_subida;
float frequencia, etanolpor , tempC, fq, old_etanolpor, tempCacum, tempCmedia;
unsigned int  state_main, old_state_main, Dupla, Sequencial; 
int16 time, tempo_de_zero, ciclo, rpm, temp4, temp1, temp2, temp;
int8 stepper_state = 0, position, tensao, pos2, pos1, loop, temp3;
signed int pos3;
BYTE const POSITIONS[144]={ 0b0010,//0 começa aqui   00 nao usa.........1 = phase, 0 = rotation
                            0b0011,//1
                            0b0010,//2
                            0b0011,//3
                            0b0010,//4
                            0b0011,//5
                            0b0010,//6
                            0b0011,//7
                            0b0010,//8
                            0b0001,//9  phase
                            0b0000,//10 phase
                            0b0001,//11 phase
                            0b0010,//12 
                            0b0011,//13
                            0b0010,//14
                            0b0011,//15
                            0b0010,//16
                            0b0011,//17
                            0b0010,//18
                            0b0011,//19
                            0b0010,//20
                            0b0011,//21
                            0b0010,//22
                            0b0011,//23
                            0b0010,//24
                            0b0011,//25
                            0b0010,//26
                            0b0011,//27
                            0b0010,//28
                            0b0011,//29
                            0b0010,//30
                            0b0011,//31
                            0b0010,//32
                            0b0001,//33 phase
                            0b0000,//34 phase
                            0b0001,//35 phase
                            0b0010,//36
                            0b0011,//37
                            0b0010,//38
                            0b0011,//39
                            0b0010,//40
                            0b0011,//41
                            0b0010,//42
                            0b0011,//43
                            0b0010,//44
                            0b0001,//45 phase
                            0b0000,//46 phase
                            0b0001,//47 phase
                            0b0010,//48
                            0b0011,//49
                            0b0010,//50
                            0b0011,//51
                            0b0010,//52
                            0b0011,//53
                            0b0010,//54
                            0b0011,//55
                            0b0010,//56
                            0b0011,//57
                            0b0010,//58
                            0b0011,//59
                            0b0010,//60
                            0b0011,//61
                            0b0010,//62
                            0b0011,//63
                            0b0010,//64
                            0b0011,//65
                            0b0010,//66
                            0b0011,//67
                            0b0010,//68
                            0b0001,//69 phase-dente
                            0b0001,//70 phase-dente
                            0b0001,//71 phase-dente
                            0b0010,//72
                            0b0011,//73
                            0b0010,//74
                            0b0011,//75
                            0b0010,//76
                            0b0011,//77
                            0b0010,//78
                            0b0011,//79
                            0b0010,//80
                            0b0001,//81 phase
                            0b0000,//82 phase
                            0b0001,//83 phase
                            0b0010,//84
                            0b0011,//85
                            0b0010,//86
                            0b0011,//87
                            0b0010,//88
                            0b0011,//89
                            0b0010,//90
                            0b0011,//91
                            0b0010,//92
                            0b0011,//93
                            0b0010,//94
                            0b0011,//95
                            0b0010,//96
                            0b0011,//97
                            0b0010,//98
                            0b0011,//99
                            0b0010,//100
                            0b0011,//101
                            0b0010,//102
                            0b0011,//103
                            0b0010,//104
                            0b0011,//105
                            0b0010,//106
                            0b0011,//107
                            0b0010,//108
                            0b0011,//109
                            0b0010,//110
                            0b0011,//111
                            0b0010,//112
                            0b0011,//113
                            0b0010,//114
                            0b0011,//115
                            0b0010,//116
                            0b0001,//117 phase
                            0b0000,//118 phase
                            0b0001,//119 phase
                            0b0010,//120
                            0b0011,//121
                            0b0010,//122
                            0b0011,//123
                            0b0010,//124
                            0b0011,//125
                            0b0010,//126
                            0b0011,//127
                            0b0010,//128
                            0b0011,//129
                            0b0010,//130
                            0b0011,//131
                            0b0010,//132
                            0b0011,//133
                            0b0010,//134
                            0b0011,//135
                            0b0010,//136
                            0b0011,//137
                            0b0010,//138
                            0b0011,//139
                            0b0010,//140
                            0b0011,//141  -phase-dente
                            0b0011,//142  -phase-dente
                            0b0011};//143 -phase-dente
                            
//-----------------------------------------------------------------------------------------

BYTE const POSITIONS2[144]={ 0b0010,//0 começa aqui   00 nao usa.........1 = phase, 1 = rotation
                             0b0011,//1
                             0b0010,//2
                             0b0011,//3
                             0b0000,//4  phase
                             0b0001,//5  phase
                             0b0000,//6  phase
                             0b0001,//7  phase
                             0b0000,//8  phase
                             0b0001,//9  phase
                             0b0000,//10 phase
                             0b0001,//11 phase
                             0b0000,//12 phase
                             0b0001,//13 phase
                             0b0000,//14 phase
                             0b0001,//15 phase
                             0b0000,//16 phase
                             0b0001,//17 phase
                             0b0000,//18 phase
                             0b0001,//19 phase
                             0b0000,//20 phase
                             0b0001,//21 phase
                             0b0000,//22 phase
                             0b0001,//23 phase
                             0b0000,//24 phase
                             0b0001,//25 phase
                             0b0010,//26 
                             0b0011,//27
                             0b0010,//28
                             0b0011,//29
                             0b0010,//30
                             0b0011,//31
                             0b0010,//32
                             0b0011,//33 
                             0b0010,//34 
                             0b0011,//35 
                             0b0010,//36
                             0b0011,//37
                             0b0010,//38
                             0b0011,//39
                             0b0010,//40
                             0b0011,//41
                             0b0010,//42
                             0b0011,//43
                             0b0010,//44
                             0b0011,//45 
                             0b0010,//46 
                             0b0011,//47 
                             0b0010,//48
                             0b0011,//49
                             0b0010,//50
                             0b0011,//51
                             0b0010,//52
                             0b0011,//53
                             0b0010,//54
                             0b0011,//55
                             0b0010,//56
                             0b0011,//57
                             0b0010,//58
                             0b0011,//59
                             0b0010,//60
                             0b0011,//61
                             0b0010,//62
                             0b0011,//63
                             0b0010,//64
                             0b0011,//65
                             0b0010,//66
                             0b0011,//67
                             0b0010,//68
                             0b0011,//69  -phase-dente
                             0b0011,//70  -phase-dente
                             0b0011,//71  -phase-dente
                             0b0010,//72
                             0b0011,//73
                             0b0010,//74
                             0b0011,//75
                             0b0010,//76
                             0b0011,//77
                             0b0010,//78
                             0b0011,//79
                             0b0010,//80
                             0b0011,//81 
                             0b0010,//82 
                             0b0011,//83 
                             0b0010,//84
                             0b0011,//85
                             0b0010,//86
                             0b0011,//87
                             0b0010,//88
                             0b0011,//89
                             0b0010,//90
                             0b0011,//91
                             0b0010,//92
                             0b0011,//93
                             0b0010,//94
                             0b0011,//95
                             0b0010,//96
                             0b0011,//97
                             0b0010,//98
                             0b0011,//99
                             0b0010,//100
                             0b0011,//101
                             0b0010,//102
                             0b0011,//103
                             0b0010,//104
                             0b0011,//105
                             0b0010,//106
                             0b0011,//107
                             0b0010,//108
                             0b0011,//109
                             0b0010,//110
                             0b0011,//111
                             0b0010,//112
                             0b0011,//113
                             0b0010,//114
                             0b0011,//115
                             0b0010,//116
                             0b0011,//117 
                             0b0010,//118 
                             0b0011,//119 
                             0b0010,//120
                             0b0011,//121
                             0b0010,//122
                             0b0011,//123
                             0b0010,//124
                             0b0011,//125
                             0b0010,//126
                             0b0011,//127
                             0b0010,//128
                             0b0011,//129
                             0b0010,//130
                             0b0011,//131
                             0b0010,//132
                             0b0011,//133
                             0b0010,//134
                             0b0011,//135
                             0b0010,//136
                             0b0011,//137
                             0b0010,//138
                             0b0011,//139
                             0b0010,//140
                             0b0011,//141  -phase-dente
                             0b0011,//142  -phase-dente
                             0b0011};//143 -phase-dente
//-------------------------------------------------------------------------------------------------------------------
//BYTE const POSITIONS3[0]={
                             //("\f > "), 
                             //("\f >> "),
                             //("\f >>> "),
                             //("\f >>>> "),
                             //("\f >>>>> "),
                             //("\f >>>>>> "), 
                             //("\f >>>>>>> "),
                             //("\f >>>>>>>> "),
                             //("\f >>>>>>>>> ")};
                          
//-------------------------------------------------------------------------------------------------------------------


void etanometro();
void galtemp();
void igtipo();
void readbutton();
void VW_ENGINE(); 
void GMB_FIAT_ENGINE();
void PSA_ENGINE();
void FORD_ROCAN_ENGINE();
void FORD_DURATEC_ENGINE();
void FORD_SIGMA_ENGINE();
void NISSAN_ENGINE();

//INTERRUPTS FUNCTIONS
//-------------------------------------------------------------------------------------------------------------------

#int_ccp2                                                                       //INTERRUPCAO PARA ETANOMETRO
void isr()
{
   set_timer1(36);                                                              //CORREÇÃO DO TEMPO INICIAL
   borda_de_subida = CCP_1;
   borda_de_descida = periodo = CCP_2;
}

//------------------------------------------------------------------------------------------------------------------

#int_ext                                                                        //INTERRUPCAO PARA PUSHBUTTON
void ext_isr(void)
{  
   time = 0;
   while(!(input(button)))
        {
         time = time + 1;
        }
   if(time > 1000)                                                               //DEBONCE PARA FILTRAGEM DO BOTAO
     {
      state_main = state_main + 1;
     }
      time = 0;
}   

//----------------------------------------------------------------------------------------------------------------------

//PROGRAMA PRINCIPAL---------------------------------------------------------------------------------------------

void main(void)
{
//SETUPS--------------------------------------------------------------------------------------------------------
   
   lcd_init();
   
   setup_adc_ports(RA0_RA1_RA3_ANALOG);                                         //SETUP PARA PORTA A0,A1 E A3 COM ENTRADA ANALOGICA
   setup_adc(ADC_CLOCK_INTERNAL);                                               //SETUP PARA USO DO CLOCK INTERNO NO ADC
   
   setup_timer_1(T1_INTERNAL);                                                  // LIGA TIMER 1
   setup_ccp1(CCP_CAPTURE_RE);                                                  // CAPTURA A CADA BORDA DE SUBIDA
   setup_ccp2(CCP_CAPTURE_FE);                                                  // CAPTURA A CADA BORDA DE DESCIDA
   enable_interrupts(INT_CCP2);                                                 // INTERROMPE NA BORDA DE DESCIDA
   
   setup_timer_0(RTCC_INTERNAL);                                                //LIGA O TIMER 0 INTERNO
   enable_interrupts(INT_EXT);                                                  //USO DA INTERRUPCAO PELO PUSHBUTTON
   ext_int_edge(0, H_TO_L);                                                     //INTERRUPCAO DO TIMER 0 PELO BOTAO NA BORDA DE DESCIDA
   
   enable_interrupts(GLOBAL);                                                   //HABILITA A INTERRUPCAO GLOBAL

   temp = temp1;
   tempC = tempCacum;
   temp1 = 0;
   temp2 = 0;
   tensao = 0;
   tempCacum = 0;
   ciclo = 0;
   loop = 0;
   pos1 = 0;
   pos2 = 0;
   pos3 = 0;
   output_E(0b0011);

//---------------------------------------------------------------------------------------------------------------------   
   
//ROTINA DE INTRODUCAO NO DISPLAY------------------------------------------------------------------------------
   
   lcd_putc("\f > ");
   delay_ms(100);
   lcd_putc("\f >> ");
   delay_ms(100);
   lcd_putc("\f >>> ");
   delay_ms(100);
   lcd_putc("\f  >>> ");
   delay_ms(100);
   lcd_putc("\f H >>> ");
   delay_ms(100);
   lcd_putc("\f SH >>> ");
   delay_ms(100);
   lcd_putc("\f OSCH >>> ");
   delay_ms(100);
   lcd_putc("\f BOSCH >>> ");
   delay_ms(100);
   lcd_putc("\f  BOSCH >>> ");
   delay_ms(100);
   lcd_putc("\f < BOSCH >>> ");
   delay_ms(100);
   lcd_putc("\f << BOSCH >>> ");
   delay_ms(100);
   lcd_putc("\f <<< BOSCH >>> ");
   delay_ms(1300);
   lcd_putc("\f");
   delay_ms(100);
   lcd_putc("\f <<< BOSCH >>> ");
   lcd_putc("\n<<RBLA - CaP1>> ");
   delay_ms(500);
   lcd_putc("\f  <<< BOSCH >>> ");
   lcd_putc("\n <<RBLA - CaP1>> ");
   delay_ms(500);
   lcd_putc("\f <<< BOSCH >>> ");
   lcd_putc("\n<<RBLA - CaP1>> ");
   delay_ms(500);
   lcd_putc("\f  <<< BOSCH >>> ");
   lcd_putc("\n <<RBLA - CaP1>> ");
   delay_ms(500);
   lcd_putc("\fFlex Data Access \n   Version 02 ");
   delay_ms(1300);
   lcd_putc("\fFlex Data Access \n  GS/EAP22-LA ");
   delay_ms(1300);
   lcd_putc("\f       by \n  Rodrigo B.A.");
   delay_ms(1300);
  
//----------------------------------------------------------------------------------------------------------------------   

   state_main = 1;                                                              //FACILIDADE PARA O APLICADOR SEMPRE INICIANDO DIRETO COM A PRIMEIRA FUNCAO
   old_state_main = 0;                                                          //ZERA ESTA VARIAVEL AQUI

   while(true)                                                                  //LOOP DE VAREDURA DAS FUNCOES
        {
        while(input(pin_b0));
        output_low(pin_b1);
        delay_ms(1000);
        
        while(!input(pin_b0));
        output_low(pin_b1);
        delay_ms(1000);
         
        }   
}

//----------------------------------------------------------------------------------------------------------------------

//FUNÇOES----------------------------------------------------------------------------------------------------------
/*
void etanometro()
   {
    if (!(old_state_main == 1))
     {
      delay_us(50);
      lcd_putc("\fTemp.: | Ethan.:");
     }
      tempoalta = (borda_de_descida - borda_de_subida);
      tempobaixa = periodo - tempoalta;
      frequencia = (1/((float)periodo*0.000001));
      old_etanolpor = etanolpor;
      etanolpor = frequencia - 50.1;                                            //AJUSTE CONFORME ETANOMETRO ANTERIOR NO DINAMOMETRO
      tempC = ((((float)tempobaixa*0.1) - 198)/2.4);                            //AJUSTE PARA CARRO
      tempCacum = tempCacum + tempc;
      ciclo = ciclo + 1;
     if (ciclo == 100)
      {
       if ( (frequencia >= 50) && (frequencia < 163) )                          // Teste de presença de sinal
        {
         tempCmedia = ((float)tempCacum/ciclo);
         if ( (frequencia >= 150) && (frequencia <= 163) )                      //Mantem 100% neste ponto
          {
           etanolpor = 100;
          }
           delay_us(50);
           printf(lcd_putc,"\n%3.1fßC | %3.1f%\%  ", tempCmedia , etanolpor);
           ciclo = 0;
           tempCmedia = 0;
           tempCacum = 0;
        }
       if ( (frequencia < 50) || (frequencia > 163) )
        {
         delay_us(50);
         printf(lcd_putc,"\n  {No  Signal}   ");
         ciclo = 0;
         tempCmedia = 0;
         tempCacum = 0;
        }
       }
       old_state_main = 1;
       return;
}

//---------------------------------------------------------------------------------------------------------------

void igtipo()
{  
    if (!(old_state_main == 2))
     {  
      delay_us(50);
      lcd_putc("\f Ignition Type:");
      //lcd_putc("\n {No  Ignition} ");
     }
    if(!(Dupla == 1))
     {       
      if ((input(ig1)) + (input(ig2)) == 2)
       {
        lcd_putc("\n     Double     ");
       }
        Sequencial = 0;
        Dupla = 1;
        break;
     }
    if(!(Sequencial == 1))
     {
      if ((input(ig1)) + (input(ig2)) == 1)
       {
        lcd_putc("\n     Single     ");
       }
       Sequencial = 1;
       Dupla = 0;
       break;
     }
    if ((input(ig1) + (input(ig2)) == 0))
     {
      tempo_de_zero = tempo_de_zero + 1;
      if(tempo_de_zero>10000)
       {
        lcd_putc("\n {No  Ignition} ");
        Sequencial = 0;
        Dupla = 0;
        tempo_de_zero = 0;    
        break;
       }
     }
     old_state_main = 2; 
     return;
}

//-------------------------------------------------------------------------------------------------------------------------

void galtemp()
{
    if (!(old_state_main == 3))
     {
      set_adc_channel(0);                                                       //SETUP PARA ADC NO CANAL 0
      delay_us(50);
      lcd_putc("\f Fuel rail temp: \n<<<<< Wait >>>>>");
     }
      loop = loop + 1; 
      delay_ms(125);
      tensao = read_adc();
      if (loop == 1)
      {
         pos1 = tensao;
      }
      if (loop == 2)
      {
         pos2 = tensao;
         if (tensao >2)
         {
         pos3 = pos1 - pos2;
         if ((pos3 >= -1) && (pos3 <= 1))
            {
            if ((tensao >= 20)&&(tensao <40))
            {
            tensao = tensao + 6;                                                //Correcao da curva de temp
            }
            if ((tensao >= 40)&&(tensao <50))
            {
            tensao = tensao + 13;                                               //Correcao da curva de temp
            }
            if ((tensao >= 50)&&(tensao <=255))
            {
            tensao = tensao + 19;
            }
            temp3 = tensao + 4;                                                 //Calculo com base em 10mV/grau celcius
            temp4 = ((long)temp3*1.8)+32;                                       //Correcao para F
            delay_ms(125);
            printf(lcd_putc,"\n   %ußC | %lußF  ",temp3,temp4);                 //CALIBRACAO CONFORME APARELHO EXTERNO
            }
         }
         if (tensao < 2)
            {
            delay_us(20);
            lcd_putc("\n{Termopar: fail}");
            } 
            loop = 0; 
            pos1 = 0;
            pos2 = 0;
            pos3 = 0;
            delay_ms(2000);
      }      
      old_state_main = 3;
      return;
}

//----------------------------------------------------------------------------------------------------------------

void VW_ENGINE()
{   
    if (!(old_state_main == 4))
     {
      set_adc_channel(1);                                                       //SETUP PARA ADC NO CANAL 1
      delay_us(50);
      lcd_putc("\f>  VWB ENGINE   \n<<< ME7.5.30 >>>");
     }
      old_state_main = 4;
      return;
} 

//----------------------------------------------------------------------------------------------------------------

void GMB_FIAT_ENGINE()
{
    if (!(old_state_main == 5))
     {
      set_adc_channel(1);                                                       //SETUP PARA ADC NO CANAL 1
      delay_us(50);
      lcd_putc("\f>GMB & FIAT ENGINE \n<<< ME 7.9.9 >>>");
     }
      old_state_main = 5;
      return;
}
//----------------------------------------------------------------------------------------------------------------

void PSA_ENGINE()
{
    if (!(old_state_main == 6))
     {
      set_adc_channel(1);                                                       //SETUP PARA ADC NO CANAL 1
      delay_us(50);
      lcd_putc("\f>  PSA ENGINE \n<<< ME 7.4.9 >>>");
     }   
      old_state_main = 6;
      return;
}
//----------------------------------------------------------------------------------------------------------------

void FORD_ROCAN_ENGINE()
{
    if (!(old_state_main == 7))
     {
     set_adc_channel(1);                                                        //SETUP PARA ADC NO CANAL 1
      delay_us(50);
      lcd_putc("\f>FORD ROC ENGINE \n<<< ME17.0.2 >>>");
     }
      old_state_main = 7;
      return;
}
//----------------------------------------------------------------------------------------------------------------

void FORD_DURATEC_ENGINE()
{
    if (!(old_state_main == 8))
     {
      set_adc_channel(1);                                                       //SETUP PARA ADC NO CANAL 1
      delay_us(50);
      lcd_putc("\f>FORD DUR ENGINE \n<<< ME17.0.2 >>>");
      delay_ms(1000);
      loop = 0;
      temp1 = 0;
     }
     while ((!(input(start_rotation))))
         {
          output_E ((POSITIONS[ stepper_state ]));
          stepper_state = stepper_state + 1;
          delay_us((long)position * 4);
          if (stepper_state == 144)
           {
           stepper_state = 0;
           }
         }
     if (input(start_rotation))
      {
      stepper_state = 0;
      output_E(0b0011);
      delay_ms(1000);
      position = read_adc();                                                    //para A/D de 8 bits temos 256 posicoes
      fq = ((float)1/((float)position * 0.000001));                             // calculo da frequencia para o valor do adc
      rpm = ((long)fq/1.18);                                                    // calculo do rpm
      delay_ms(50);
      printf(lcd_putc,"\n Setup = %luRPM   ",(long)rpm/4);
      //delay_us(50);
      //lcd_putc("\n  <<< Stop >>>   ");
      //delay_ms(500);
      //lcd_putc("\n                 ");
      //delay_ms(400);
      }
      old_state_main = 8;
      return;
}
//----------------------------------------------------------------------------------------------------------------
void FORD_SIGMA_ENGINE()
{
    if (!(old_state_main == 9))
     {
      set_adc_channel(1);                        //SETUP PARA ADC NO CANAL 1
      delay_us(50);
      lcd_putc("\f>FORD SIG ENGINE \n<<< ME17.0.2 >>>");
      delay_ms(1000);
      loop = 0;
      temp1 = 0;
     }
      while ((!(input(start_rotation))))
         {
          output_E ((POSITIONS2[ stepper_state ]));
          stepper_state = stepper_state + 1;
          delay_us((long)position * 4);
          if (stepper_state == 144)
           {
           stepper_state = 0;
           }
         }
     if (input(start_rotation))
      {
      stepper_state = 0;
      output_E(0b0011);
      delay_ms(1000);
      position = read_adc();                                                    //para A/D de 8 bits temos 256 posicoes
      fq = ((float)1/((float)position * 0.000001));                             // calculo da frequencia para o valor do adc
      rpm = ((long)fq/1.18);                                                    // calculo do rpm 
      delay_ms(50);
      printf(lcd_putc,"\n Setup = %luRPM   ",(long)rpm/4);
      //delay_us(50);
      //lcd_putc("\n  <<< Stop >>>   ");
      //delay_ms(500);
      //lcd_putc("\n                 ");
      //delay_ms(400);
      }
      old_state_main = 9;
      return;
}

//----------------------------------------------------------------------------------------------------------------

void NISSAN_ENGINE()
{
    if (!(old_state_main == 10))
     {
      set_adc_channel(1);                                                       //SETUP PARA ADC NO CANAL 1
      delay_us(50);
      lcd_putc("\f> NISSAN ENGINE \n<<< ME7.9.20 >>>");
     }
     old_state_main = 10;
     return;
}
//----------------------------------------------------------------------------------------------------------------
*/


