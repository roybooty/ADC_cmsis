#include "stm32f103xb.h"
#include <stdint.h>
#include <stm32f1xx.h>

int main(void) {
  RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_ADC1EN;
  RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;

  GPIOA->CRL &= ~GPIO_CRL_CNF0_Msk;
  GPIOA->CRL |= (GPIO_CRL_CNF0_1 | GPIO_CRL_MODE0_1);

  GPIOA->CRL &= ~GPIO_CRL_CNF1_Msk;

  ADC1->SQR3 |= (1U << ADC_SQR3_SQ1_Pos);
  ADC1->SMPR2 |= (0b001 << ADC_SMPR2_SMP1_Pos);
  ADC1->CR2 |= ADC_CR2_ADON;

  for(uint32_t x=0;x<7;x++);
  ADC1->CR2 |= ADC_CR2_RSTCAL;
  while( ADC1->CR2 & ADC_CR2_RSTCAL);


  TIM2->ARR = 4049;
  TIM2->CCMR1 |= (TIM_CCMR1_OC1M | TIM_CCMR1_OC1M_1);
  TIM2->CCER |= TIM_CCER_CC1E;
  TIM2->CR1 |= TIM_CR1_CEN;

  while(1){
      ADC1->CR2 |= ADC_CR2_ADON;
      for(uint32_t x=0;x < 7;x++);
      while(!(ADC1->SR & ADC_SR_EOC));
      TIM2->CCR1 = (ADC1->DR & 0XFFFF)+1;

  }
}
