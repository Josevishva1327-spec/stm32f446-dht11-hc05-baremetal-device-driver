#include <stm32f4xx.h>

#define GPIOAEN       (1U<<0)
#define PIN7          (1U<<7)
#define data_pin       PIN7
#define Timah2_en     (1U<<0)
#define Timah3_en     (1U<<1)
#define CR1_CEN       (1U<<0)

#define SR_UIF        (1U<<0)
#define EGR_UG        (1U<<0)
#define CCER_CC2S     (1U<<8)
#define CCER_CC2E     (1U<<4)

#define SR_CC2IF      (1U<<2)

static void uart_set_baudrate(USART_TypeDef *USARTx, uint32_t PeriphClk, uint32_t BaudRate);
static uint16_t compute_uart_bd(uint32_t PeriphClk, uint32_t BaudRate);

void uart1_tx_init(void);
void uart1_write(int ch);
void uart1_print(char *s);

#define UART1EN       (1U<<4)

#define SYS_FREQ      16000000
#define APB2_CLK      SYS_FREQ

// CHANGE THIS: HC-05 default is usually 9600 or 38400
#define UART_BAUDRATE 9600

#define CR1_TE        (1U<<3)
#define CR1_UE        (1U<<13)
#define SR_TXE        (1U<<7)

void DHT_init(void);
void Thimah(int ps,int ar);
void THimal_alterNate(void);
void wait_init(void);
void TIMot3_capture (void);
int wait_capture(void);
int Sensor_Readme(void);
void stringo(uint8_t x,uint8_t y,char buff1[]);


uint16_t timestamp =0;
uint16_t High_pulse=0;
uint16_t BitoZH=0;
uint16_t BitoZL=0;
uint8_t X_factor=0;
uint8_t Temperature=0;
uint8_t Temp_Dec=0;
uint8_t Humidity=0;
uint8_t Humid_Dec=0;
uint8_t CHecksum=0;


int main(void)
{

		DHT_init();

	Thimah(1600,200);

	while(1)
		{
		if(TIM2->SR & SR_UIF)
	{
	    TIM2->CR1 &= ~CR1_CEN;// Stop timer
	    TIM2->SR &= ~SR_UIF;    // Clear update flag
	    GPIOA->BSRR = (1U<<7);
	    break;// Release DATA line
	}
		}

	 THimal_alterNate();

	Thimah(16,183);
	 wait_init();
	TIMot3_capture ();


	Humidity = Sensor_Readme();
	Humid_Dec = Sensor_Readme();
	Temperature = Sensor_Readme();
	Temp_Dec = Sensor_Readme();
	CHecksum = Sensor_Readme();

	  char buff1[5]={0};




	  uart1_tx_init();

	  while(1)
	    {
		  uart1_print("Temperature: ");
		  stringo(Temperature, Temp_Dec, buff1);
		  uart1_print(buff1);

		  uart1_print(" C   Humidity: ");
		  stringo(Humidity, Humid_Dec, buff1);
		  uart1_print(buff1);

		  uart1_print(" %\r\n");

	        for(volatile int i = 0; i < 1000000; i++);
	    }
}

void DHT_init(void)
{
	RCC->AHB1ENR |=GPIOAEN;
	GPIOA->MODER |=(1U<<14);
	GPIOA->MODER &=~(1U<<15);
	GPIOA->OTYPER |=data_pin;
	GPIOA->BSRR =(1U<<23);
	GPIOA->PUPDR &= ~(3U<<14);
	GPIOA->PUPDR |=  (1U<<14);
}

void THimal_alterNate(void)
{
	GPIOA->MODER &=~(1U<<14);
	GPIOA->MODER |=(1U<<15);
	GPIOA->AFR[0] &= ~(0xFU << 28);
	GPIOA->AFR[0] |=  (2U << 28);

}

void wait_init(void)
{

while(1)
	{
	if(TIM2->SR & SR_UIF)
{
    TIM2->CR1 &= ~CR1_CEN;// Stop timer
    TIM2->SR &= ~SR_UIF;    // Clear update flag
    break;// Release DATA line
}
	}
}

void Thimah(int ps,int ar)
{
	RCC->APB1ENR |= Timah2_en;
	TIM2->PSC = ps-1;
	TIM2->ARR = ar-1;
	TIM2->EGR = EGR_UG;      // Force update event to load PSC immediately
	TIM2->SR &= ~SR_UIF;
	TIM2->CNT = 0;
	TIM2->CR1|= CR1_CEN;


}

void TIMot3_capture (void)
{

 RCC->APB1ENR |=Timah3_en;
 TIM3->PSC = 16-1;
 TIM3->ARR = 0xFFFF;
 TIM3->CR1 &= ~CR1_CEN;
 TIM3->CCMR1 =CCER_CC2S;
 TIM3->CCER |=  (1U<<5) | (1U<<7);
 TIM3->EGR = EGR_UG;
 TIM3->SR &= ~SR_UIF;
 TIM3->CNT = 0;
 TIM3->CCER|=CCER_CC2E;
 TIM3->CR1|= CR1_CEN;

}


int wait_capture(void)
{
    // Wait for rising edge
    while(1)
    {
        while(!(TIM3->SR & SR_CC2IF)) { }

        timestamp = TIM3->CCR2;

        if(GPIOA->IDR & PIN7)
        {
            BitoZH = timestamp;
            break;
        }
    }

    // Wait for falling edge
    while(1)
    {
        while(!(TIM3->SR & SR_CC2IF)) { }

        timestamp = TIM3->CCR2;

        if(!(GPIOA->IDR & PIN7))
        {
            BitoZL = timestamp;
            break;
        }
    }

    High_pulse = (uint16_t)(BitoZL - BitoZH);

    return High_pulse;
}

int Sensor_Readme(void)
{
    X_factor = 0;

    for(int i=0; i<8; i++)
    {
        High_pulse = wait_capture();

        if(High_pulse > 60)
        {
            X_factor = (X_factor << 1) | 1U;
        }
        else
        {
            X_factor = (X_factor << 1);
        }
    }

    return X_factor;
}


void uart1_tx_init(void)
{
    RCC->AHB1ENR |= GPIOAEN;

    GPIOA->MODER &= ~(3U << 18);
    GPIOA->MODER |=  (2U << 18);

    GPIOA->AFR[1] &= ~(0xFU << 4);
    GPIOA->AFR[1] |=  (0x7U << 4);

    RCC->APB2ENR |= UART1EN;

    uart_set_baudrate(USART1, APB2_CLK, UART_BAUDRATE);

    USART1->CR1 = CR1_TE;
    USART1->CR1 |= CR1_UE;
}

void uart1_write(int ch)
{
    while(!(USART1->SR & SR_TXE)) {}
    USART1->DR = (ch & 0xFF);
}

void uart1_print(char *s)
{
    while(*s != '\0')
    {
        uart1_write(*s);
        s++;
    }
}

static void uart_set_baudrate(USART_TypeDef *USARTx, uint32_t PeriphClk, uint32_t BaudRate)
{
    USARTx->BRR = compute_uart_bd(PeriphClk, BaudRate);
}

static uint16_t compute_uart_bd(uint32_t PeriphClk, uint32_t BaudRate)
{
    return ((PeriphClk + (BaudRate / 2U)) / BaudRate);
}

void stringo(uint8_t x,uint8_t y,char buff1[])
{

    uint8_t rev_num = 0;

   volatile int music=1;

    for(volatile int m=0;m<=1;m++) {
        rev_num =  x % 10;
        x /= 10;
       buff1[music]=48 + rev_num;
        music--;
    }

   buff1[2]= '.';
   buff1[4]= '\0';
    buff1[3]=48+y;




}

