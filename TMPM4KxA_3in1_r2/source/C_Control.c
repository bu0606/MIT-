/**
 ****************************************************************************
 * @file	C_Control.c
 * @brief	Motor vector control Source File
 * @version V1.0
 *
 * DO NOT USE THIS SOFTWARE WITHOUT THE SOFTWARE LICENSE AGREEMENT.
 * 
 * Copyright(C) Toshiba Electronic Device Solutions Corporation 2023
 *****************************************************************************
 */
#include <stdlib.h>

#include "ipdefine.h"
#include "HPFC_drv.h"
#include "D_Driver.h"
#include "D_Para.h"
#include "E_Sub.h"
#include "HPFC_para.h"
#include "B_User.h"
#define DEFINE_APP
#include "C_Control.h"
#undef DEFINE_APP


#if defined(__MOTOR_DEBUG)

	#define	STAGE_HISTORY(x)		stage_history(x)

	void stage_history(vector_t* const _motor)
	{
		if (_motor->stage_his[4] != _motor->stage.main)
		{
			_motor->stage_his[0] = _motor->stage_his[1];
			_motor->stage_his[1] = _motor->stage_his[2];
			_motor->stage_his[2] = _motor->stage_his[3];
			_motor->stage_his[3] = _motor->stage_his[4];
			_motor->stage_his[4] = _motor->stage.main;
		}
	}
#else /* defined(__MOTOR_DEBUG) */
	#define	STAGE_HISTORY(x)		/* */
#endif /* defined(__MOTOR_DEBUG) */

/*===================================================================*
	  Proto Type Definition
 *===================================================================*/
/**
 *********************************************************************************************
 * @brief		Control RefModel function.
 *
 * @param		vector_t* const	_motor			The structure address for motor vector control.
 *
 * @return		none
 *********************************************************************************************
 */
void C_Control_Ref_Model_0(vector_t* const _motor)
{
	if (_motor->usr.com_user.onoff == CLEAR)
	{
		_motor->stage.main = cStop;							/* Set STOP Stage */
		_motor->stage.sub = cStep0;
	}
	else if (_motor->drv.state.all != 0)
	{
		_motor->stage.main = cEmergency;					/* Set Emergency Stage */
		_motor->stage.sub = cStep0;
	}
	else if ((_motor->usr.com_user_1.onoff == CLEAR) && (_motor->usr.com_user.onoff == SET))
	{
		_motor->stage.main = cBootstrap;					/* Set bootstrap Stage */
		_motor->stage.sub = cStep0;
	}
	else if ((_motor->stage.main == cBootstrap) && (_motor->stage.sub == cStepEnd))
	{
		_motor->stage.main = cInitposition;					/* Set positioning Stage */
		_motor->stage.sub = cStep0;
	}
	else if ((_motor->stage.main == cInitposition) && (_motor->stage.sub == cStepEnd))
	{
		_motor->stage.main = cForce;						/* Set Force Stage */
		_motor->stage.sub = cStep0;
	}
	else if ((_motor->stage.main == cForce) && (_motor->stage.sub == cStepEnd))
	{
		_motor->stage.main = cChange_up;					/* Set change-up Stage */
		_motor->stage.sub = cStep0;
	}
	else if ((_motor->stage.main == cChange_up) && (_motor->stage.sub == cStepEnd))
	{
		_motor->stage.main = cSteady_A;						/* Set Steady Stage */
		_motor->stage.sub = cStep0;
	}

	_motor->usr.com_user_1 = _motor->usr.com_user;			/* Save user command */
	STAGE_HISTORY(_motor);
}


/**
 *********************************************************************************************
 * @brief	   Control RefModel function.
 *
 * @param	   vector_t* const _motor		  The structure address for motor vector control.
 *
 * @return	  none
 *********************************************************************************************
 */
void C_Control_Ref_Model_1(vector_t* const _motor)
{
	if (_motor->usr.com_user.onoff == CLEAR)
	{
		_motor->stage.main = cStop;							/* Set STOP Stage */
		_motor->stage.sub = cStep0;
	}
	else if (_motor->drv.state.all != 0)
	{
		_motor->stage.main = cEmergency;					/* Set Emergency Stage */
		_motor->stage.sub = cStep0;
	}
	else if ((_motor->usr.com_user_1.onoff == CLEAR) && (_motor->usr.com_user.onoff == SET))
	{
		_motor->stage.main = cBootstrap;					/* Set bootstrap Stage */
		_motor->stage.sub = cStep0;
	}
	else if ((_motor->stage.main == cBootstrap) && (_motor->stage.sub == cStepEnd))
	{
		_motor->stage.main = cInitposition;					/* Set positioning Stage */
		_motor->stage.sub = cStep0;
	}
	else if ((_motor->stage.main == cInitposition) && (_motor->stage.sub == cStepEnd))
	{
		_motor->stage.main = cForce;						/* Set Force Stage */
		_motor->stage.sub = cStep0;
	}
	else if ((_motor->stage.main == cForce) && (_motor->stage.sub == cStepEnd))
	{
		_motor->stage.main = cChange_up;					/* Set change-up Stage */
		_motor->stage.sub = cStep0;
	}
	else if ((_motor->stage.main == cChange_up) && (_motor->stage.sub == cStepEnd))
	{
		_motor->stage.main = cSteady_A;						/* Set Steady Stage */
		_motor->stage.sub = cStep0;
	}

	_motor->usr.com_user_1 = _motor->usr.com_user;			/* Save user command */
	STAGE_HISTORY(_motor);
}


/**
 *********************************************************************************************
 * @brief		Common function
 *
 * @param		vector_t* const	_motor			The structure address for motor vector control.
 *
 * @return		none
 *********************************************************************************************
 */
void C_Common(vector_t* const _motor)
{
	/* Option setting */
	_motor->drv.command.encoder = _motor->usr.com_user.encoder;
	_motor->drv.command.modul = _motor->usr.com_user.modul;

	/* Shift PWM change Control */
	C_ShiftPWM_Control(_motor);

	_motor->drv.chkpls = _motor->para.chkpls;
}


/**
 *********************************************************************************************
 * @brief		Stop stage function.
 *
 * @param		vector_t* const	_motor			The structure address for motor vector control.
 *
 * @return		none
 *********************************************************************************************
 */
void C_Stage_Stop(vector_t* const _motor)
{
	vectorcmd_t cmdbuf;
	pfc_t *const _pfc = &Hpfc;

	if (_motor->stage.main == cStop)
	{
		switch (_motor->stage.sub)
		{
			case cStep0:
				_motor->stage.sub = cStep1;
				cmdbuf.F_vcomm_theta = CLEAR;
				cmdbuf.F_vcomm_omega = CLEAR;
				cmdbuf.F_vcomm_current = CLEAR;
				cmdbuf.F_vcomm_volt = CLEAR;
				cmdbuf.F_vcomm_Edetect = CLEAR;
				cmdbuf.F_vcomm_Idetect = CLEAR;
				cmdbuf.F_vcomm_onoff = CLEAR;
				__disable_irq();
				_motor->drv.vector_cmd = cmdbuf;
				_motor->stage.itr = ciStop;
				_motor->drv.theta_com = 0;
				_motor->drv.theta.word = 0;
				_motor->drv.omega_com.word = 0;
				_motor->drv.omega.word = 0;

				if (_motor->motor_type == cCOMP)
				{
					_pfc->drv.ac.power_mode = cPowerOFF;
					_pfc->judgevac.Vdq_sum = 0;
					_pfc->judgevac.cnt_vdq = 0;
					_pfc->drv.Vdc_ref = 0;
					_pfc->drv.val_tgt_Vdc = 0;
					_pfc->drv.val_tgt_Vdc_temp = 0;
					_pfc->drv.target_Vdc = 0;
					_pfc->drv.target_Vdc_buf = 0;
					_pfc->drv.target_Vdc_now = 0;
					_pfc->drv.target_Vdc_now_tmp = 0;
					_pfc->drv.start_point_Vdc = 0;
					_pfc->drv.delta_point_Vdc = 0;
					_pfc->drv.Iac_amp_ref = 0;
					_pfc->drv.Iac_amp_ref_I = 0;
					_pfc->drv.Iac_amp_ref_P = 0;

					_motor->drv.idetect_error = 0;
					_motor->spd_power_limit = cHZ_E_NORMAL_COMP;
				}

#if !defined(__USE_VE_COMP) || !defined(__USE_VE_FAN)
				_motor->drv.Vq_com.word = 0;
				_motor->drv.Vd_com.word = 0;
#endif /* !defined(__USE_VE_COMP) || !defined(__USE_VE_FAN) */
				_motor->drv.Iq_com.word = 0;
				_motor->drv.Id_com.word = 0;

				C_ShiftPWM_Control(_motor);						/* Init Shift pwm control */

				__enable_irq();

				break;
			case cStep1:
				break;
			default:
				break;
		}
	}
}


/**
 *********************************************************************************************
 * @brief		Emergency stage function.
 *
 * @param		vector_t* const	_motor			The structure address for motor vector control.
 *
 * @return		none
 *********************************************************************************************
 */
void C_Stage_Emergency(vector_t* const _motor)
{
	vectorcmd_t cmdbuf;

	if (_motor->stage.main == cEmergency)
	{
		switch (_motor->stage.sub)
		{
			case cStep0:
				cmdbuf.F_vcomm_theta = CLEAR;
				cmdbuf.F_vcomm_omega = CLEAR;
				cmdbuf.F_vcomm_current = CLEAR;
				cmdbuf.F_vcomm_volt = CLEAR;
				cmdbuf.F_vcomm_Edetect = CLEAR;
				cmdbuf.F_vcomm_Idetect = CLEAR;
				cmdbuf.F_vcomm_onoff = CLEAR;
				__disable_irq();
				_motor->drv.vector_cmd = cmdbuf;
				_motor->stage.itr = ciEmergency;
				C_ShiftPWM_Control(_motor);						/* Init Shift pwm control */
				__enable_irq();
				_motor->stage.sub = cStep1;
				break;
			default:
				break;
		}
	}
}


/**
 *********************************************************************************************
 * @brief		Bootstrap stage function.
 *
 * @param		vector_t* const	_motor			The structure address for motor vector control.
 *
 * @return		none
 *********************************************************************************************
 */
void C_Stage_Bootstrap(vector_t* const _motor)
{
	vectorcmd_t cmdbuf;

	if (_motor->stage.main == cBootstrap)
	{
		switch (_motor->stage.sub)
		{
			case cStep0:
				cmdbuf.F_vcomm_theta = CLEAR;
				cmdbuf.F_vcomm_omega = CLEAR;
				cmdbuf.F_vcomm_current = CLEAR;
				cmdbuf.F_vcomm_volt = CLEAR;
				cmdbuf.F_vcomm_Edetect = CLEAR;
				cmdbuf.F_vcomm_Idetect = CLEAR;
				cmdbuf.F_vcomm_onoff = SET;
				__disable_irq();
				_motor->drv.vector_cmd = cmdbuf;
				_motor->stage.itr = ciBootstrap;
				C_ShiftPWM_Control(_motor);						/* Init Shift pwm control */
				__enable_irq();

				_motor->stage_counter = 0;
				_motor->stage.sub = cStep1;
				/* No break. Continue to the next statements. */

			case cStep1:
				_motor->stage_counter++;
				if (_motor->stage_counter >= _motor->para.time.bootstp)
				{
					_motor->stage.sub = cStepEnd;
				}
				break;

			default:
				break;
		}
	}
}


/**
 *********************************************************************************************
 * @brief		Initposition stage function.
 *
 * @param		vector_t* const	_motor			The structure address for motor vector control.
 *
 * @return		none
 *********************************************************************************************
 */
void C_Stage_Initposition_0(vector_t* const _motor)
{
	vectorcmd_t cmdbuf;

	if (_motor->stage.main == cInitposition)
	{
		switch (_motor->stage.sub)
		{
			case cStep0:
				cmdbuf.F_vcomm_theta = CLEAR;
				cmdbuf.F_vcomm_omega = CLEAR;
				cmdbuf.F_vcomm_current = CLEAR;
				cmdbuf.F_vcomm_volt = SET;
				cmdbuf.F_vcomm_Edetect = CLEAR;
				cmdbuf.F_vcomm_Idetect = SET;
				cmdbuf.F_vcomm_onoff = SET;
				__disable_irq();
				_motor->drv.vector_cmd = cmdbuf;
				(_motor->boot_type == cBoot_v) ? (_motor->stage.itr = ciInitposition_v) : (_motor->stage.itr = ciInitposition_i);
				_motor->drv.Vd_out = 0;							/* for Volt control */
				_motor->drv.omega_com.word = 0;
				_motor->drv.Iq_com.word = 0;
				_motor->drv.Id_com.word = 0;
				/*_motor->drv.Id_com.word = abs(_motor->usr.Id_st_user) << 16;	*/	/* for PI debug */
				_motor->drv.theta_com = _motor->usr.lambda_user;
				C_ShiftPWM_Control(_motor);						/* Init Shift pwm control */
				__enable_irq();

				_motor->stage_counter = 0;
				_motor->stage.sub = cStep1;
				/* No break. Continue to the next statements. */

			case cStep1:
				_motor->drv.Id_com.word += (abs(_motor->usr.Id_st_user) << 16) / _motor->para.time.initpos;

				if (_motor->drv.Id_com.word > abs(_motor->usr.Id_st_user) << 16)
				{
					_motor->drv.Id_com.word = abs(_motor->usr.Id_st_user) << 16;
				}

				if (_motor->boot_type == cBoot_v)
				{
					_motor->drv.Vd_out += _motor->para.vd_pos / _motor->para.time.initpos;


					if (_motor->drv.Vd_out > _motor->para.vd_pos)
					{
						_motor->drv.Vd_out = _motor->para.vd_pos;
					}
				}

				/* trans stage */
				_motor->stage_counter++;
				if (_motor->stage_counter >= _motor->para.time.initpos)
				{
					_motor->drv.Id_com.word = abs(_motor->usr.Id_st_user) << 16;
					_motor->drv.Vd_out = _motor->para.vd_pos;	/* for Volt control */

					if (_motor->para.time.initpos == 0)			/* no wait? */
					{
						_motor->stage.sub = cStepEnd;
					}
					else
					{
						_motor->stage_counter = 0;
						_motor->stage.sub = cStep2;
					}
				}
				break;

			case cStep2:
				_motor->stage_counter++;
				if (_motor->stage_counter >= _motor->para.time.initpos2)
				{
					_motor->stage.sub = cStepEnd;
				}
				break;

			case cStepEnd:
				break;

			default:
				break;
		}
	}
}


/**
 *********************************************************************************************
 * @brief		Initposition stage function.
 *
 * @param		vector_t* const	_motor			The structure address for motor vector control.
 *
 * @return		none
 *********************************************************************************************
 */
void C_Stage_Initposition_1(vector_t* const _motor)
{
	vectorcmd_t cmdbuf;

	if (_motor->stage.main == cInitposition)
	{
		switch (_motor->stage.sub)
		{
			case cStep0:
				cmdbuf.F_vcomm_theta = CLEAR;
				cmdbuf.F_vcomm_omega = CLEAR;
				cmdbuf.F_vcomm_current = CLEAR;
				cmdbuf.F_vcomm_volt = SET;
				cmdbuf.F_vcomm_Edetect = CLEAR;
				cmdbuf.F_vcomm_Idetect = SET;
				cmdbuf.F_vcomm_onoff = SET;
				__disable_irq();
				_motor->drv.vector_cmd = cmdbuf;
				(_motor->boot_type == cBoot_v)? (_motor->stage.itr = ciInitposition_v) : (_motor->stage.itr = ciInitposition_i);
				_motor->drv.Vd_out = 0;	 /* for Volt control */
				_motor->drv.omega_com.word = 0;
				_motor->drv.Iq_com.word = 0;
				_motor->drv.Id_com.word = 0;

				_motor->drv.theta_com = _motor->usr.lambda_user;
				C_ShiftPWM_Control(_motor); /* Init Shift pwm control */
				__enable_irq();

				_motor->stage_counter = 0;
				_motor->stage.sub = cStep1;
			/* No break. Continue to the next statements. */

			case cStep1:
				_motor->drv.Id_com.word += (abs(_motor->usr.Id_st_user) << 16) / _motor->para.time.initpos;

				if (_motor->drv.Id_com.word > abs(_motor->usr.Id_st_user) << 16)
				{
					_motor->drv.Id_com.word = abs(_motor->usr.Id_st_user) << 16;
				}

				/* for volatge control */
				_motor->drv.Vd_out += abs(_motor->para.vd_pos) / _motor->para.time.initpos;
				if (_motor->drv.Vd_out > abs(_motor->para.vd_pos))
				{
					_motor->drv.Vd_out = _motor->para.vd_pos;
				}

				/* trans stage */
				_motor->stage_counter++;
				if (_motor->stage_counter >= _motor->para.time.initpos)
				{
					_motor->drv.Id_com.word = abs(_motor->usr.Id_st_user) << 16;
					_motor->drv.Vd_out = _motor->para.vd_pos;   /* for voltage control */

					_motor->stage_counter = 0;
					if (_motor->motor_type == cCOMP)
					{
						_motor->stage.sub = cStep2;
					}
					else
					{
						_motor->stage.sub = cStepEnd;
					}

				}
				break;

			case cStep2:
				_motor->stage_counter++;
				if (_motor->stage_counter >= _motor->para.time.initpos2)
				{
					_motor->stage.sub = cStepEnd;
				}

				break;

			case cStepEnd:
				break;

			default:
				break;
		}
	}
}


/**
 *********************************************************************************************
 * @brief		Force stage function.
 *
 * @param		vector_t* const	_motor			The structure address for motor vector control.
 *
 * @return		none
 *********************************************************************************************
 */
void C_Stage_Force_0(vector_t* const _motor)
{
	vectorcmd_t cmdbuf;

	if (_motor->stage.main == cForce)
	{
		switch (_motor->stage.sub)
		{
			case cStep0:
				cmdbuf.F_vcomm_theta = SET;
				cmdbuf.F_vcomm_omega = CLEAR;
				cmdbuf.F_vcomm_current = CLEAR;
				cmdbuf.F_vcomm_volt = SET;
				cmdbuf.F_vcomm_Edetect = SET;
				cmdbuf.F_vcomm_Idetect = SET;
				cmdbuf.F_vcomm_onoff = SET;
				__disable_irq();
				_motor->drv.vector_cmd = cmdbuf;
				(_motor->boot_type == cBoot_v) ? (_motor->stage.itr = ciForce_v) : (_motor->stage.itr = ciForce_i);
				_motor->drv.Iq_com.word = 0;
				_motor->drv.Id_com.word = abs(_motor->usr.Id_st_user) << 16;
				C_ShiftPWM_Control(_motor);						/* Init Shift pwm control */
				__enable_irq();
				_motor->stage.sub = cStep1;

				/* No break. Continue to the next statements. */

			case cStep1:
				if (_motor->stage.itr == ciForce_v)
				{
					if (abs(_motor->drv.omega_com.half[1]) < _motor->para.omega_v2i)
					{
						q31_t	vd_add;
						vd_add = (abs(_motor->drv.omega_com.half[1]) * _motor->para.spd_coef) << 1;
						_motor->drv.Vd_out = vd_add + _motor->para.vd_pos;
					}
					else
					{
						_motor->stage.itr = ciForce_i;			/* current control */
					}
				}

				/* If reach minimum frequency, it change to cStepEnd */
				if (abs(_motor->drv.omega_com.half[1]) >= _motor->para.omega_min)
				{
					_motor->stage.sub = cStepEnd;
				}

				/* No break. Continue to the next statements. */

			case cStepEnd:
				/* Update drive frequency. */
				_motor->drv.omega_com.word = C_command_limit_sub(_motor->drv.omega_com.word,
				                             _motor->usr.omega_user.word,
				                             _motor->para.sp_ud_lim_f.word,
				                             _motor->para.sp_ud_lim_f.word);
				break;
			default:
				break;
		}
	}
}


/**
 *********************************************************************************************
 * @brief		Force stage function.
 *
 * @param		vector_t* const	_motor			The structure address for motor vector control.
 *
 * @return		none
 *********************************************************************************************
 */
void C_Stage_Force_1(vector_t* const _motor)
{
	vectorcmd_t cmdbuf;

	if (_motor->stage.main == cForce)
	{
		switch (_motor->stage.sub)
		{
			case cStep0:
				cmdbuf.F_vcomm_theta = SET;
				cmdbuf.F_vcomm_omega = CLEAR;
				cmdbuf.F_vcomm_current = CLEAR;
				cmdbuf.F_vcomm_volt = SET;
				cmdbuf.F_vcomm_Edetect = SET;
				cmdbuf.F_vcomm_Idetect = SET;
				cmdbuf.F_vcomm_onoff = SET;
				__disable_irq();
				_motor->drv.vector_cmd = cmdbuf;
				(_motor->boot_type == cBoot_v)? (_motor->stage.itr = ciForce_v) : (_motor->stage.itr = ciForce_i);
				_motor->drv.Iq_com.word = 0;
				_motor->drv.Id_com.word = abs(_motor->usr.Id_st_user) << 16;
				C_ShiftPWM_Control(_motor); /* Init Shift pwm control */
				__enable_irq();
				_motor->stage.sub = cStep1;
			/* No break. Continue to the next statements. */

			case cStep1:
				if (_motor->stage.itr == ciForce_v)
				{
					if (abs(_motor->drv.omega_com.half[1]) < _motor->para.omega_v2i)
					{
						q31_t vd_add;
						vd_add = (abs(_motor->drv.omega_com.half[1]) * _motor->para.spd_coef) << 1;
						_motor->drv.Vd_out = vd_add + _motor->para.vd_pos;
					}
					else
					{
						_motor->stage.itr = ciForce_i;  /* current control */
					}
				}

				/* If reach minimum frequency, it change to cStepEnd */
				if (abs(_motor->drv.omega_com.half[1]) >= _motor->para.omega_min)
				{
					_motor->stage.sub = cStepEnd;
				}

			/* No break. Continue to the next statements. */

			case cStepEnd:
				/* Update drive frequency. */
				_motor->drv.omega_com.word = C_command_limit_sub(_motor->drv.omega_com.word,
											 _motor->usr.omega_user.word,
											 _motor->para.sp_ud_lim_f.word, _motor->para.sp_ud_lim_f.word);
				if (abs(_motor->drv.omega_com.half[1]) >= _motor->para.omega_min)
				{
					_motor->drv.omega_com.half[1] = _motor->para.omega_min;
				}

				break;

			default:
				break;
		}
	}
}


/**
 *********************************************************************************************
 * @brief		Change_up stage function.
 *
 * @param		vector_t* const	_motor			The structure address for motor vector control.
 *
 * @return		none
 *********************************************************************************************
 */
void C_Stage_Change_up(vector_t* const _motor)
{
	vectorcmd_t cmdbuf;
	q31_t id_temp, iq_temp;
	static q31_u S_lambda_cal;

	if (_motor->stage.main == cChange_up)
	{
		switch (_motor->stage.sub)
		{
			case cStep0:
				_motor->stage.sub = cStep1;
				S_lambda_cal.word = 0;
				cmdbuf.F_vcomm_theta = SET;
				cmdbuf.F_vcomm_omega = SET;
				cmdbuf.F_vcomm_current = CLEAR;
				cmdbuf.F_vcomm_volt = SET;
				cmdbuf.F_vcomm_Edetect = SET;
				cmdbuf.F_vcomm_Idetect = SET;
				cmdbuf.F_vcomm_onoff = SET;
				__disable_irq();
				_motor->drv.vector_cmd = cmdbuf;
				_motor->stage.itr = ciChange_up;
				C_ShiftPWM_Control(_motor);						/* Init Shift pwm control */
				__enable_irq();
				/* No break. Continue to the next statements. */

			case cStep1:
				S_lambda_cal.word += _motor->para.delta_lambda;

				if (S_lambda_cal.word > (ELE_DEG(90) << 16))
				{
					S_lambda_cal.word = ELE_DEG(90) << 16;
				}
				id_temp = (_motor->usr.Id_st_user * E_Cosine(S_lambda_cal.half[1])) << 1;
				iq_temp = (_motor->usr.Iq_st_user * E_Sine(S_lambda_cal.half[1])) << 1;

				id_temp = abs(id_temp);
				iq_temp = abs(iq_temp);
				if (_motor->usr.omega_user.half[1] < 0)
				{
					iq_temp *= (-1);
				}

				__disable_irq();
				_motor->drv.Id_com.word = id_temp;
				_motor->drv.Iq_com.word = iq_temp;
				__enable_irq();

				/* Update drive frequency. */
				_motor->drv.omega_com.word = C_command_limit_sub(_motor->drv.omega_com.word,
											 _motor->usr.omega_user.word,
											 _motor->para.sp_ud_lim_f.word,
											 _motor->para.sp_ud_lim_f.word);

				if (S_lambda_cal.word >= (ELE_DEG(90) << 16))
				{
					_motor->stage_counter = 0;
					_motor->stage.sub = cStep2;
				}
				break;

			case cStep2:
				_motor->drv.Id_com.word = 0;
				_motor->drv.Iq_com.word = abs(_motor->usr.Iq_st_user) << 16;
				if (_motor->usr.omega_user.half[1] < 0)
				{
					_motor->drv.Iq_com.word *= (-1);
				}

				/* Update drive frequency. */
				_motor->drv.omega_com.word = C_command_limit_sub(_motor->drv.omega_com.word,
											 _motor->usr.omega_user.word,
											 _motor->para.sp_ud_lim_f.word,
											 _motor->para.sp_ud_lim_f.word);

				_motor->stage_counter++;
				/* End of change time? */
				if (_motor->stage_counter >= _motor->para.time.go_up)
				{
					/* Set the Force Stage time */
					_motor->stage.sub = cStepEnd;
				}
				break;

			default:
				break;
		}
	}
}


/**
 *********************************************************************************************
 * @brief		Steady_A stage function.
 *
 * @param		vector_t* const	_motor			The structure address for motor vector control.
 *
 * @return		none
 *********************************************************************************************
 */
void C_Stage_Steady_A(vector_t* const _motor)
{
	vectorcmd_t cmdbuf;

	if (_motor->stage.main == cSteady_A)
	{
		switch (_motor->stage.sub)
		{
			case cStep0:
				cmdbuf.F_vcomm_theta = SET;
				cmdbuf.F_vcomm_omega = SET;
				cmdbuf.F_vcomm_current = SET;
				cmdbuf.F_vcomm_volt = SET;
				cmdbuf.F_vcomm_Edetect = SET;
				cmdbuf.F_vcomm_Idetect = SET;
				cmdbuf.F_vcomm_onoff = SET;
				__disable_irq();
				_motor->drv.vector_cmd = cmdbuf;
				_motor->stage.itr = ciSteady_A;
				C_ShiftPWM_Control(_motor);						/* Init Shift pwm control */
				__enable_irq();
				_motor->stage.sub = cStep1;
				/* No break. Continue to the next statements. */

			case cStep1:
				/* Update drive frequency. */
				_motor->drv.omega_com.word = C_command_limit_sub(_motor->drv.omega_com.word,
				                             _motor->usr.omega_user.word,
				                             _motor->para.sp_up_lim_s.word,
				                             _motor->para.sp_dn_lim_s.word);

				_motor->drv.Id_com.word = 0;

				break;

			default:
				break;
		}
	}
}


/**
 *********************************************************************************************
 * @brief		command_limit_sub function.
 *
 * @param		q31_t	_now					Now value
 * @param		q31_t	_target					Target value
 * @param		q31_t	_lim_up					Acceleration value
 * @param		q31_t	_lim_down				Deceleration value
 *
 * @return		q31_t							Update value
 *********************************************************************************************
 */
q31_t C_command_limit_sub(q31_t _now, q31_t _target, q31_t _lim_up, q31_t _lim_down)
{
	q31_t lim_target;

	if (_now == _target)
	{
		lim_target = _target;
	}
	else
	{
		if (_now >= 0)
		{
			/* now speed is positive */
			if (_now < _target)
			{
				/* UP */
				lim_target = __QADD(_now, _lim_up);
				lim_target = ((_target > lim_target) ? lim_target : _target);
			}
			else
			{
				/* DOWN */
				lim_target = __QSUB(_now, _lim_down);
				lim_target = ((_target < lim_target) ? lim_target : _target);
			}
		}
		else
		{
			/* now speed is negative */
			if (_now > _target)
			{
				/* UP */
				lim_target = __QSUB(_now, _lim_up);
				lim_target = ((_target < lim_target) ? lim_target : _target);
			}
			else
			{
				/* DOWN */
				lim_target = __QADD(_now, _lim_down);
				lim_target = ((_target > lim_target) ? lim_target : _target);
			}
		}
	}
	return lim_target;
}



/**
 *********************************************************************************************
 * @brief		Control Shift PWM
 *
 * @param		vector_t* const	_motor			The structure address for motor vector control.
 *
 * @return		none
 *********************************************************************************************
 */
void C_ShiftPWM_Control(vector_t* const _motor)
{

	if (_motor->shunt_type == c1shunt)
	{
		if (_motor->usr.com_user.spwm == 1)
		{
			switch (_motor->stage.itr)
			{
				case ciInitposition_i:
				case ciForce_i:
				case ciInitposition_v:
				case ciForce_v:
				case ciChange_up:
				case ciSteady_A:
					/* Shift PWM ON/OFF */
					if (abs(_motor->drv.omega_com.half[1]) >= _motor->para.spwm_threshold)
					{
						_motor->drv.command.spwm = 0;				/* Shift off */

					}
					else if (abs(_motor->drv.omega_com.half[1]) < _motor->para.spwm_threshold)
					{
						_motor->drv.command.spwm = 1;				/* Shift on */
					}
					break;
				default:
					_motor->drv.command.spwm = 0;					/* Shift off */
					break;
			}
		}
		else
		{
			_motor->drv.command.spwm = 0;							/* Shift off */
		}
	}
	else
	{
		/* 3-shunt */
		_motor->drv.command.spwm = 0;
	}
}

/*********************************** END OF FILE ******************************/
