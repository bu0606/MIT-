/**
 ****************************************************************************
 * @file	initial.h
 * @brief	Initialize Definitions
 * @version	V1.0
 *
 * DO NOT USE THIS SOFTWARE WITHOUT THE SOFTWARE LICENSE AGREEMENT.
 * 
 * Copyright(C) Toshiba Electronic Device Solutions Corporation 2023
 *****************************************************************************
 */
#ifndef _INITIAL_H
#define _INITIAL_H

#undef EXTERN
#ifdef DEFINE_APP
#define EXTERN
#else
#define EXTERN  extern
#endif


/*===================================================================*
	  Proto Type Definition
 *===================================================================*/
EXTERN	void	init_Timer_interval4kH(void);
EXTERN	void	init_ENCen(void);
EXTERN	void	init_ADCen(void);
EXTERN	void	init_PMDen(void);
EXTERN	void	init_VEen(void);
EXTERN	void	init_PORT(void);
EXTERN	void	init_WDT(void);
EXTERN	void	Delay(uint16_t _cnt);
#undef EXTERN
#endif /* _INITIAL_H */


/*************************** END OF FILE **************************************/
