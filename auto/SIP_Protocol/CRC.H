// CRC.h
 void InitPageCRC16(void);
 void AppendPageCRC16(unsigned char c);
 unsigned short ResultPageCRC16(void);

 void InitImageCRC16(void);
 void AppendImageCRC16(unsigned char c);
 unsigned short ResultImageCRC16(void);

 unsigned short calccrc16(unsigned char *ch,unsigned int nchars);
 void CRCTest(void);



