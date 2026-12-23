#ifndef	ALLHEADS_H
#define ALLHEADS_H

#include "StdAfx.h"
#include <assert.h>
#include <afxmt.h>
#include "../Common/RuntimeNumber.h"
#include "AccountClock.h"

#include "Typedef.h"
#ifdef	ENCRYPT
	#include "EncryptServer.h"
#endif
#include "IniFile.h"
#include "LogFile.h"
#include "ThreadBase.h"
#include "ServerSocket.h"
#include "ListenSocket.h"
#include "LoginThread.h"
#include "PointThread.h"
#include "OnlineTable.h"

#include "Account.h"

#include "Global.h"

#endif