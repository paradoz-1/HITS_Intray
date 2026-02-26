#ifndef	___multimedia_timers___
#define	___multimedia_timers___


#include	<mmsystem.h>


#include "IoPStatus.h"
class CMMTimers
{
public:
	CMMTimers(UINT resolution);
	virtual ~CMMTimers();

	UINT	getTimerRes() { return timerRes; };
	bool	startTimer(UINT period,bool oneShot);
	bool	stopTimer();
	void timerProc() ;
    CIoPStatus Iopproc;

    


protected:
	UINT	timerRes;
	UINT	timerId;
};


#endif