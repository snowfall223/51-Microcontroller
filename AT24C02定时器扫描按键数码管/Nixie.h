#ifndef __Nixie__H__
#define __Nixie__H__

void Nixie_SetBuf(unsigned char location,number);
void Nixie_Scan(unsigned char location,number);
void Nixie_Loop(void);

#endif