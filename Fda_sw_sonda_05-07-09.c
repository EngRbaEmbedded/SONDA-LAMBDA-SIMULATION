#if defined(__PCM__)
#include <16F877A.h>
#use delay(clock=4000000)
#fuses XT,NOWDT,NOPROTECT,NOLVP,DEBUG,PUT,NOBROWNOUT,NOCPD,NOWRT                                                    //Botao ext tem prioridade em relacao ao ccp2
#include <lcd.c>
#use standard_io (A)
#use standard_io (B)
#use standard_io (C)
#use standard_io (D)
#use standard_io (E)


//-------------------------------------------------------------------------------------------------------------------
unsigned int  state_main;
int16 time;

void main(void)
 {  
   lcd_init();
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
   lcd_putc("\fSonda Generation");
   delay_ms(1300);                                                                             //ZERA ESTA VARIAVEL AQUI

   while(true)                                                                  //LOOP DE VAREDURA DAS FUNCOES
        {
        while(!(input(pin_b5)))
        {
         time = time + 1;
        }
        if(time > 100)                                                          //DEBONCE PARA FILTRAGEM DO BOTAO
        {
        state_main = state_main + 1;
        }
        time = 0;
        while(!(input(pin_b4)))
        {
         time = time + 1;
        }
        if(time > 100)                                                               //DEBONCE PARA FILTRAGEM DO BOTAO
        {
        state_main = state_main - 1;
        }
        time = 0;
        while(input(pin_b0));
        output_low(pin_b1);
        delay_ms(state_main);
        
        while(!input(pin_b0));
        output_high(pin_b1);
        delay_ms(state_main);
        
        delay_us(50);
        printf(lcd_putc,"\n    %3ums   ", state_main);
        
        if ((state_main == 100)||(state_main == 255))
        {
        state_main = 0;
        }   
      }
}


