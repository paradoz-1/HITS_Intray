/* DOMINO.H */
/* DOMINO DEVICE DRIVER */
/* Modified:	Joel Harhellier		96/09/09	First issue */

#ifndef _DOMINO_
#define _DOMINO_

/* Euresys includes */
#include <e_type.h>


/****************************************************************************/
/* DOMINO STATUS CODE                                                       */
#define DOMINO_ACQUISITION_IN_PROGRESS  1
#define DOMINO_TRANSFER_IN_PROGRESS		1
#define DOMINO_NO_EVENT                 1
#define DOMINO_OK						0
#define DOMINO_ERROR_INVALID_HANDLE		-1
#define DOMINO_ERROR_IN_USE             -2
#define DOMINO_ERROR_DEVICE_NOT_FOUND	-3
#define DOMINO_ERROR_HARDWARE_FAILURE   -4
#define DOMINO_ERROR_CANNOT_SET_BUFFER  -5
#define DOMINO_ERROR_TIMEOUT            -6
#define DOMINO_ERROR_NO_MORE_BUFFERS    -7
#define DOMINO_ERROR_NO_TRANSFER_BUFFER -8
#define DOMINO_ERROR_INVALID_PARAMETER  -9
#define DOMINO_ERROR_NOT_SUPPORTED      -10
#define DOMINO_ERROR_NO_TSR             -11


/***************************************************************************/
/* DOMINO MISCELANEOUS DEFINITIONS                                         */
#define DOMINO_BUFFER_ALIGNMENT 0


/***************************************************************************/
/* DOMINO FLAGS                                                            */
#define DOMINO_ACQUIRE_CONTINUOUS	0x00000001L
#define DOMINO_ACQUIRE_ARM          0x00000002L
#define DOMINO_ACQUIRE_WAIT         0x00000004L
#define DOMINO_ACQUIRE_TRANSFER     0x00000008L
#define DOMINO_ACQUIRE_INC          0x00000010L
#define DOMINO_ACQUIRE_UP_FIELD     0x00000040L
#define DOMINO_ACQUIRE_DW_FIELD     0x00000080L

#define DOMINO_TRANSFER_WAIT        0x00000020L
#define DOMINO_PCI_SAFE_MODE        0x00001000L

#define DOMINO_ACQUIRE_LUT			0x00000100L
#define DOMINO_ACQUIRE_OVERLAY      0x00000200L

#define DOMINO_VISUALIZE			0x00000400L
#define DOMINO_VISUALIZE_OVERLAY	0x00000800L

#define DOMINO_ACQUIRE_TRIGGER_UP   0x00002000L
#define DOMINO_ACQUIRE_TRIGGER_DOWN 0x00004000L
#define DOMINO_ACQUIRE_TRIGGER_HIGH 0x00008000L
#define DOMINO_ACQUIRE_TRIGGER_LOW  0x00010000L

#define DOMINO_TRANSFER_FROM_DOMINO 0x00000001L
#define DOMINO_TRANSFER_TO_DOMINO   0x00000000L

#define DOMINO_NO_FILTER			0x00000000L
#define DOMINO_FILTER_8_MHZ			0x00000004L
#define DOMINO_FILTER_5_MHZ			0x00000008L
#define DOMINO_FILTER_2_MHZ			0x0000000CL
#define DOMINO_FILTER_PAL			0x00000002L
#define DOMINO_FILTER_NTSC			0x00000001L
#define DOMINO_FILTER_VCR           0x00000200L

#define DOMINO_BUFFER_MIRROR        0x00000001L
#define DOMINO_BUFFER_INTERLACE     0x00000002L
#define DOMINO_OVERLAY_BUFFER       0x80000000L

#define DOMINO_LUT_OVERLAY			0x00000000L
#define DOMINO_LUT_TRANSFORM        0x00000001L

#define DOMINO_VISU_SVGA			0x00000000L
#define DOMINO_VISU_CCIR			0x00000001L
#define DOMINO_VISU_VGA             0x00000002L
#define DOMINO_VISU_EIA             0x00000003L
#define DOMINO_VISU_DISABLE         0x00000004L

#define DOMINO_STATUS_HLOCK			0x00000001L
#define DOMINO_STATUS_VLOCK			0x00000002L

#define DOMINO_TRIGGER_HIGH         0x00000000L
#define DOMINO_TRIGGER_GOING_HIGH   0x00000001L
#define DOMINO_TRIGGER_LOW          0x00000002L
#define DOMINO_TRIGGER_GOING_LOW    0x00000003L
#define DOMINO_TRIGGER_GOING_ANY    0x00000004L
#define DOMINO_TRIGGER_NOW          0x00000005L

#define DOMINO_TRIGGER_IO1          0x00000003L
#define DOMINO_TRIGGER_D1           0x00000003L
#define DOMINO_TRIGGER_IO2          0x00000002L
#define DOMINO_TRIGGER_D2           0x00000002L
#define DOMINO_TRIGGER_IO3          0x00000001L
#define DOMINO_TRIGGER_DV           0x00000001L
#define DOMINO_TRIGGER_IO4          0x00000000L
#define DOMINO_TRIGGER_DH           0x00000000L

#define DOMINO_TS_TIMING_VALID      0x00000001L
#define DOMINO_TS_BUFFER_VALID      0x00000002L
#define DOMINO_TS_FILTERS_VALID     0x00000004L
#define DOMINO_TS_VIDEO_VALID       0x00000008L
#define DOMINO_TS_SYNC_VALID        0x00000010L
#define DOMINO_TS_GAIN_VALID        0x00000020L
#define DOMINO_TS_OFFSET_VALID      0x00000040L
#define DOMINO_TS_WAITCOUNT_VALID   0x00000100L
#define DOMINO_TS_ARMCOUNT_VALID	0x00000200L

#define DOMINO_VSYNC_VALDV          0x10000000L
#define DOMINO_VSYNC_VALIO5         0x20000000L
#define DOMINO_VSYNC_VALIO6         0x30000000L
#define DOMINO_VSYNC_VALIO7         0x40000000L

#define DOMINO_OFFSET_DEFAULT		0.0
#define DOMINO_GAIN_DEFAULT			1.0


/***************************************************************************/
/* DOMINO EVENTS                                                           */
#define DOMINO_EV_END_ACQUISITION           0
#define DOMINO_EV_END_PCI_TFR				1
#define DOMINO_EV_ASYNC_RESET               2
#define DOMINO_EV_BEGIN_PCI_TFR				3
#define DOMINO_EV_COMMAND_COMPLETE			4
#define DOMINO_EV_USER1                     5
#define DOMINO_EV_USER2						6
#define DOMINO_EV_USER3						7
#define DOMINO_EV_USER4						8
#define DOMINO_EV_STATUS                    9
#define DOMINO_EV_END_OVL_TFR               10

#define DOMINO_MAX_EVENTS					11


/***************************************************************************/
/* USER FUNCTIONS                                                          */
#define DOMINO_USR_NONE						0
#define DOMINO_USR_SELECT_CHANNEL			1
#define DOMINO_USR_INCREMENT_CHANNEL		2
#define DOMINO_USR_EVENT					3
#define DOMINO_USR_CHECK_SYNC               4


/***************************************************************************/
/* SAVE IMAGE                                                              */
#define DOMINO_SAVEIMAGE_TIFF				0
#define DOMINO_SAVEIMAGE_TIFF_COMP			1
#define DOMINO_SAVEIMAGE_TIFF_BW			2
#define DOMINO_SAVEIMAGE_TIFF_BW_COMP		3
#define DOMINO_SAVEIMAGE_BMP				4
#define DOMINO_SAVEIMAGE_JPEG				5


/***************************************************************************/
/* COUNTERS                                                                */
#define DOMINO_GRABDELAY_CNT				0


/***************************************************************************/
/* ENVIRONMENT DECLARATION                                                 */
#if defined(BUILD_DOMINO_DRIVER)
	#if defined(__BORLANDC__)
		#if defined (_Windows)
			#define DllEntry _export WINAPI
		#else
			#define DllEntry _loadds _saveregs far
			#define WINAPI far
		#endif
	#elif defined(__WATCOMC__) 
		#define WINAPI
		#define DllEntry
	#else
		#if defined(_WINDOWS)
			#define DllEntry __declspec(dllexport) WINAPI
		#else
			#define DllEntry
			#define WINAPI far
		#endif
	#endif
#else
	#if defined(__BORLANDC__)
		#if defined(_Windows)
			#define DllEntry _import WINAPI
		#else
			#define DllEntry
			#define WINAPI far
		#endif
	#elif defined(__WATCOMC__) 
		#define WINAPI
		#define DllEntry
	#else
		#if defined(_WINDOWS)
			#define DllEntry __declspec(dllimport) WINAPI
		#else
			#define DllEntry
			#define WINAPI far
		#endif
	#endif
#endif 		/* BUILD_DOMINO_DRIVER */


#ifdef __cplusplus
extern "C" {
#endif		/* __cplusplus */

/***************************************************************************/
/* DOMINO DATA TYPES                                                       */
typedef long DOMINOHANDLE, _FAR_ *PDOMINOHANDLE;
typedef long DOMINOSTATUS;
#if defined(__cplusplus)
typedef enum {
	DOMINO_UNKNOWN = 0,
    DOMINO_MINI = 1,
	DOMINO_MAXI = 2,
	DOMINO_MEGA = 3
} DOMINOBOARDTYPE, _FAR_ *PDOMINOBOARDTYPE;
#else
typedef enum {
	DOMINO_UNKNOWN,
	DOMINO_MINI,
	DOMINO_MAXI,
	DOMINO_MEGA
} DOMINOBOARDTYPE, _FAR_ *PDOMINOBOARDTYPE;
#endif
typedef void (WINAPI *DOMINOEVENTHANDLER)(PVOID context);
typedef void (WINAPI *DOMINOCOMPLETION)(UINT32 TransferCount, PVOID Arg);

typedef struct _DOMINOIMAGEPARAMS {
	UINT32 imageWidth;					// imageWidth (as defined by the timing file)
	UINT32 imageHeight;					// imageHeight (as defined by the timing file)
    UINT32 imageBufferSize;				// true image buffer size = imageWidth*imageHeight
	UINT32 imageBufferSizeWithAlignment;// image buffer size including alignment space

	UINT32 camera;						// Camera code (as defined by the timing file)
	UINT32 standard;					// Video standard
	UINT32 scanning;					// Scan mode
	UINT32 resolution;					// Resolution
	UINT32 systemTrigger;
	UINT32 systemStrobe;
	UINT32 cablePN;
	UINT32 cableID;
	UINT32 cableAD;
	UINT32 shutterAD;
	UINT32 fieldMode;					// number of image per field pair
	UINT32 missField;					// missing field per field pair
	UINT32 sensorWidth;
	UINT32 sensorHeight;
	UINT32 lineDuration_ns;
	UINT32 pixelDuration_ps;
	UINT32 pixelFrequency_Hz;
	UINT32 hSyncOutType;
	UINT32 vSyncOutType;
	UINT32 hSyncIn;
	UINT32 vSyncIn;
	UINT32 imageScaleX;
	UINT32 imageScaleY;
	UINT32 imageOffsetX;
	UINT32 imageOffsetY;
	UINT32 shutterSpeed_us;
	UINT32 grabSync;
	UINT32 grabDelay;
	UINT32 gap;
} DOMINOIMAGEPARAMS, _FAR_ *PDOMINOIMAGEPARAMS;


typedef struct _DOMINOVISURGBLUT {
	UINT8 reserved;
	UINT8 blue;
	UINT8 green;
	UINT8 red;
} DOMINORGBLUT, _FAR_ *PDOMINORGBLUT;

typedef struct _DOMINOTRIGGERSTRUCT {
    UINT32 validFlags;
    UINT32 hTiming;
    UINT32 bufferIx;
    UINT32 filters;
	UINT32 videoInput;
	UINT32 syncInput;
    UINT32 acqFlags;
    FLOAT32 gain;
    FLOAT32 offset;
    UINT32 grabCount;
    UINT32 waitCount;
	INT32 armCount;
} DOMINOTRIGGERSTRUCT, _FAR_ *PDOMINOTRIGGERSTRUCT;

#if !defined(DOMINO_DOS16_LIBRARY) || defined(BUILD_DOMINO_DRIVER)
DOMINOHANDLE DllEntry DominoStart(int index);
DOMINOSTATUS DllEntry DominoStop(DOMINOHANDLE hDomino);
DOMINOHANDLE DllEntry DominoSetImageBuffer(DOMINOHANDLE hDomino, PVOID buffer, UINT32 bufLen, UINT32 flags, PPVOID alignedBuffer);
DOMINOSTATUS DllEntry DominoSetBufferList(DOMINOHANDLE hDomino, PDOMINOHANDLE bufList, UINT32 count);
DOMINOSTATUS DllEntry DominoSelectBuffer(DOMINOHANDLE hDomino, UINT32 buffer);
DOMINOSTATUS DllEntry DominoGetCurrentBuffer(DOMINOHANDLE hDomino, PUINT32 buffer);
DOMINOSTATUS DllEntry DominoReleaseImageBuffer(DOMINOHANDLE hDomino, DOMINOHANDLE hBuffer);
DOMINOSTATUS DllEntry DominoTransferImageFromDomino(DOMINOHANDLE hDomino, DOMINOHANDLE hBuffer, UINT32 flags);
DOMINOSTATUS DllEntry DominoTransferOverlayToDomino(DOMINOHANDLE hDomino, DOMINOHANDLE hBuffer, UINT32 flags);
DOMINOSTATUS DllEntry DominoTransferImageToDomino(DOMINOHANDLE hDomino, DOMINOHANDLE hBuffer, UINT32 flags);
DOMINOSTATUS DllEntry DominoCheckTransferStatus(DOMINOHANDLE hDomino);
DOMINOSTATUS DllEntry DominoWaitTransferEnd(DOMINOHANDLE hDomino);
DOMINOSTATUS DllEntry DominoRegisterTransferCallback(DOMINOHANDLE hDomino, DOMINOEVENTHANDLER handler, PVOID context);
DOMINOSTATUS DllEntry DominoUnregisterTransferCallback(DOMINOHANDLE hDomino);
DOMINOSTATUS DllEntry DominoAcquire(DOMINOHANDLE hDomino, UINT32 flags, UINT32 count);
DOMINOSTATUS DllEntry DominoCheckAcquisitionStatus(DOMINOHANDLE hDomino);
DOMINOSTATUS DllEntry DominoWaitAcquisitionEnd(DOMINOHANDLE hDomino);
DOMINOSTATUS DllEntry DominoRegisterAcquisitionCallback(DOMINOHANDLE hDomino, DOMINOEVENTHANDLER handler, PVOID context);
DOMINOSTATUS DllEntry DominoUnregisterAcquisitionCallback(DOMINOHANDLE hDomino);
DOMINOSTATUS DllEntry DominoEnableIO(DOMINOHANDLE hDomino, UINT32 flags);
DOMINOSTATUS DllEntry DominoWriteIO(DOMINOHANDLE hDomino, UINT32 mask, UINT32 flags);
DOMINOSTATUS DllEntry DominoReadIO(DOMINOHANDLE hDomino, PUINT32 flags);
DOMINOSTATUS DllEntry DominoSelectVideoInput(DOMINOHANDLE hDomino, UINT32 videoInput);
DOMINOSTATUS DllEntry DominoSelectSyncInput(DOMINOHANDLE hDomino, UINT32 syncInput);
DOMINOHANDLE DllEntry DominoSetInputTiming(DOMINOHANDLE hDomino, CPCHAR timingFileName);
DOMINOSTATUS DllEntry DominoReleaseInputTiming(DOMINOHANDLE hDomino, DOMINOHANDLE hTiming);
DOMINOSTATUS DllEntry DominoActivateInputTiming(DOMINOHANDLE hDomino, DOMINOHANDLE hTiming, UINT32 flags);
DOMINOSTATUS DllEntry DominoSelectOutputTiming(DOMINOHANDLE hDomino, UINT32 timing);
DOMINOSTATUS DllEntry DominoDefineActions(DOMINOHANDLE hDomino, PUINT32 actionList, PUINT32 actionParams);
DOMINOSTATUS DllEntry DominoWriteGain(DOMINOHANDLE hDomino, FLOAT32 gain);
DOMINOSTATUS DllEntry DominoReadGain(DOMINOHANDLE hDomino, PFLOAT32 gain);
DOMINOSTATUS DllEntry DominoWriteOffset(DOMINOHANDLE hDomino, FLOAT32 offset);
DOMINOSTATUS DllEntry DominoReadOffset(DOMINOHANDLE hDomino, PFLOAT32 offset);
DOMINOSTATUS DllEntry DominoTriggerEvent(DOMINOHANDLE hDomino, UINT32 event);
DOMINOSTATUS DllEntry DominoWriteCounter(DOMINOHANDLE hDomino, UINT32 counterId, UINT32 value);
DOMINOSTATUS DllEntry DominoSetWaitTimeout(DOMINOHANDLE hDomino, UINT32 timeoutMs);
DOMINOSTATUS DllEntry DominoGetImageBufferSize(DOMINOHANDLE hDomino, PUINT32 bufferSize);
DOMINOSTATUS DllEntry DominoGetImageParameters(DOMINOHANDLE hDomino, PDOMINOIMAGEPARAMS imageParams, UINT32 size);
DOMINOSTATUS DllEntry DominoGetImageParametersEx(DOMINOHANDLE hDomino, DOMINOHANDLE hTiming, PDOMINOIMAGEPARAMS imageParams, UINT32 size);
DOMINOSTATUS DllEntry DominoSelectInputFilter(DOMINOHANDLE hDomino, UINT32 filters);
DOMINOSTATUS DllEntry DominoCheckEventStatus(DOMINOHANDLE hDomino, UINT32 event);
DOMINOSTATUS DllEntry DominoWaitEvent(DOMINOHANDLE hDomino, UINT32 event);
DOMINOSTATUS DllEntry DominoRegisterEventCallback(DOMINOHANDLE hDomino, UINT32 event, DOMINOEVENTHANDLER handler, PVOID context);
DOMINOSTATUS DllEntry DominoUnregisterEventCallback(DOMINOHANDLE hDomino, UINT32 event);
DOMINOSTATUS DllEntry DominoSetLut(DOMINOHANDLE hDomino, UINT32 lut, PUINT8 lutData);
DOMINOSTATUS DllEntry DominoSetVisuLut(DOMINOHANDLE hDomino, PDOMINORGBLUT pixLutData, PDOMINORGBLUT ovlLutData);
DOMINOSTATUS DllEntry DominoGetVersion(DOMINOHANDLE hDomino, PUINT32 sn, PUINT32 dllVer, PUINT32 sysVer);
DOMINOSTATUS DllEntry DominoBoardType(DOMINOHANDLE hDomino, PDOMINOBOARDTYPE board);
DOMINOSTATUS DllEntry DominoReadPciInterval(DOMINOHANDLE hDomino, PUINT32 amdCycles);
DOMINOSTATUS DllEntry DominoSaveImage(CPCHAR name, PVOID buffer, UINT32 width, UINT32 height, INT16 fmt);
DOMINOSTATUS DllEntry DominoLoadImage(CPCHAR name, PVOID buffer, UINT32 bufferSize, PUINT32 width, PUINT32 height);
DOMINOSTATUS DllEntry DominoCheckStatus(DOMINOHANDLE hDomino, PUINT32 lockStatus);
DOMINOSTATUS DllEntry DominoSetOemKey(DOMINOHANDLE hDomino, PVOID key);
DOMINOSTATUS DllEntry DominoCheckOemKey(DOMINOHANDLE hDomino, PVOID key);
DOMINOSTATUS DllEntry DominoCheckTrigger(DOMINOHANDLE hDomino, PUINT32 triggerMask);
DOMINOSTATUS DllEntry DominoSetChannel(DOMINOHANDLE hDomino, UINT32 triggerLine, UINT32 triggerFlags, PDOMINOTRIGGERSTRUCT triggerInfo);
DOMINOSTATUS DllEntry DominoTriggerChannel(DOMINOHANDLE hDomino, UINT32 triggerLine);
DOMINOSTATUS DllEntry DominoArmChannel(DOMINOHANDLE hDomino, UINT32 triggerLine);
DOMINOSTATUS DllEntry DominoGetBoardName(DOMINOHANDLE hDomino, PCHAR name, UINT32 nameLength);
DOMINOSTATUS DllEntry DominoSetBoardName(DOMINOHANDLE hDomino, CPCHAR name);
#if !defined(DOMINO_DOS16_LIBRARY) && !defined(DOMINO_DOS32WTC_LIBRARY)
DOMINOSTATUS DllEntry DominoRegisterWindowsMessage(DOMINOHANDLE hDomino, HWND hWnd, UINT32 event);
DOMINOSTATUS DllEntry DominoGetEventList(DOMINOHANDLE hDomino, HANDLE **eventList);
#endif

#endif 		/* DOMINO_DOS_LIBRARY ; BUILD_DOMINO_DRIVER */

#if defined(DOMINO_DOS16_LIBRARY)
typedef struct {
	DOMINOHANDLE (_FAR_ *DominoStart)(int);
	DOMINOSTATUS (_FAR_ *DominoStop)(DOMINOHANDLE);
	DOMINOHANDLE (_FAR_ *DominoSetImageBuffer)(DOMINOHANDLE, PVOID, UINT32, UINT32, PPVOID);
	DOMINOSTATUS (_FAR_ *DominoSetBufferList)(DOMINOHANDLE, PDOMINOHANDLE, UINT32);
	DOMINOSTATUS (_FAR_ *DominoSelectBuffer)(DOMINOHANDLE, UINT32);
	DOMINOSTATUS (_FAR_ *DominoGetCurrentBuffer)(DOMINOHANDLE, PUINT32);
	DOMINOSTATUS (_FAR_ *DominoReleaseImageBuffer)(DOMINOHANDLE, DOMINOHANDLE);
	DOMINOSTATUS (_FAR_ *DominoTransferImageFromDomino)(DOMINOHANDLE, DOMINOHANDLE, UINT32);
	DOMINOSTATUS (_FAR_ *DominoTransferOverlayToDomino)(DOMINOHANDLE, DOMINOHANDLE, UINT32);
	DOMINOSTATUS (_FAR_ *DominoTransferImageToDomino)(DOMINOHANDLE, DOMINOHANDLE, UINT32);
	DOMINOSTATUS (_FAR_ *DominoCheckTransferStatus)(DOMINOHANDLE);
	DOMINOSTATUS (_FAR_ *DominoWaitTransferEnd)(DOMINOHANDLE);
	DOMINOSTATUS (_FAR_ *DominoRegisterTransferCallback)(DOMINOHANDLE, DOMINOEVENTHANDLER, PVOID);
	DOMINOSTATUS (_FAR_ *DominoUnregisterTransferCallback)(DOMINOHANDLE);
	DOMINOSTATUS (_FAR_ *DominoAcquire)(DOMINOHANDLE, UINT32, UINT32);
	DOMINOSTATUS (_FAR_ *DominoCheckAcquisitionStatus)(DOMINOHANDLE);
	DOMINOSTATUS (_FAR_ *DominoWaitAcquisitionEnd)(DOMINOHANDLE);
	DOMINOSTATUS (_FAR_ *DominoRegisterAcquisitionCallback)(DOMINOHANDLE, DOMINOEVENTHANDLER, PVOID);
	DOMINOSTATUS (_FAR_ *DominoUnregisterAcquisitionCallback)(DOMINOHANDLE);
	DOMINOSTATUS (_FAR_ *DominoEnableIO)(DOMINOHANDLE, UINT32);
	DOMINOSTATUS (_FAR_ *DominoWriteIO)(DOMINOHANDLE, UINT32, UINT32);
	DOMINOSTATUS (_FAR_ *DominoReadIO)(DOMINOHANDLE, PUINT32);
	DOMINOSTATUS (_FAR_ *DominoSelectVideoInput)(DOMINOHANDLE, UINT32);
	DOMINOSTATUS (_FAR_ *DominoSelectSyncInput)(DOMINOHANDLE, UINT32);
	DOMINOHANDLE (_FAR_ *DominoSetInputTiming)(DOMINOHANDLE, CPCHAR);
	DOMINOSTATUS (_FAR_ *DominoReleaseInputTiming)(DOMINOHANDLE, DOMINOHANDLE);
	DOMINOSTATUS (_FAR_ *DominoActivateInputTiming)(DOMINOHANDLE, DOMINOHANDLE, UINT32);
	DOMINOSTATUS (_FAR_ *DominoSelectOutputTiming)(DOMINOHANDLE, UINT32);
	DOMINOSTATUS (_FAR_ *DominoDefineActions)(DOMINOHANDLE, PUINT32, PUINT32);
	DOMINOSTATUS (_FAR_ *DominoWriteGain)(DOMINOHANDLE, FLOAT32);
	DOMINOSTATUS (_FAR_ *DominoReadGain)(DOMINOHANDLE, PFLOAT32);
	DOMINOSTATUS (_FAR_ *DominoWriteOffset)(DOMINOHANDLE, FLOAT32);
	DOMINOSTATUS (_FAR_ *DominoReadOffset)(DOMINOHANDLE, PFLOAT32);
	DOMINOSTATUS (_FAR_ *DominoTriggerEvent)(DOMINOHANDLE, UINT32);
	DOMINOSTATUS (_FAR_ *DominoWriteCounter)(DOMINOHANDLE, UINT32, UINT32);
	DOMINOSTATUS (_FAR_ *DominoSetWaitTimeout)(DOMINOHANDLE, UINT32);
	DOMINOSTATUS (_FAR_ *DominoGetImageBufferSize)(DOMINOHANDLE, PUINT32);
	DOMINOSTATUS (_FAR_ *DominoGetImageParameters)(DOMINOHANDLE, PDOMINOIMAGEPARAMS, UINT32);
  	DOMINOSTATUS (_FAR_ *DominoGetImageParametersEx)(DOMINOHANDLE, DOMINOHANDLE, PDOMINOIMAGEPARAMS, UINT32);
	DOMINOSTATUS (_FAR_ *DominoSelectInputFilter)(DOMINOHANDLE, UINT32);
	DOMINOSTATUS (_FAR_ *DominoCheckEventStatus)(DOMINOHANDLE, UINT32);
	DOMINOSTATUS (_FAR_ *DominoWaitEvent)(DOMINOHANDLE, UINT32);
	DOMINOSTATUS (_FAR_ *DominoRegisterEventCallback)(DOMINOHANDLE, UINT32, DOMINOEVENTHANDLER, PVOID);
	DOMINOSTATUS (_FAR_ *DominoUnregisterEventCallback)(DOMINOHANDLE, UINT32);
	DOMINOSTATUS (_FAR_ *DominoSetLut)(DOMINOHANDLE, UINT32, PUINT8);
	DOMINOSTATUS (_FAR_ *DominoSetVisuLut)(DOMINOHANDLE, PDOMINORGBLUT, PDOMINORGBLUT);
	DOMINOSTATUS (_FAR_ *DominoGetVersion)(DOMINOHANDLE, PUINT32, PUINT32, PUINT32);
	DOMINOSTATUS (_FAR_ *DominoBoardType)(DOMINOHANDLE, PDOMINOBOARDTYPE);
	DOMINOSTATUS (_FAR_ *DominoReadPciInterval)(DOMINOHANDLE, PUINT32);
	DOMINOSTATUS (_FAR_ *DominoSaveImage)(CPCHAR, PVOID, UINT32, UINT32, INT16);
	DOMINOSTATUS (_FAR_ *DominoLoadImage)(CPCHAR, PVOID, UINT32, PUINT32, PUINT32);
	DOMINOSTATUS (_FAR_ *DominoCheckStatus)(DOMINOHANDLE, PUINT32);
	DOMINOSTATUS (_FAR_ *DominoSetOemKey)(DOMINOHANDLE hDomino, PVOID key);
	DOMINOSTATUS (_FAR_ *DominoCheckOemKey)(DOMINOHANDLE hDomino, PVOID key);
	DOMINOSTATUS (_FAR_ *DominoCheckTrigger)(DOMINOHANDLE hDomino, PUINT32 triggerMask);
	DOMINOSTATUS (_FAR_ *DominoSetChannel)(DOMINOHANDLE hDomino, UINT32 triggerLine, UINT32 triggerFlags, PDOMINOTRIGGERSTRUCT triggerInfo);
	DOMINOSTATUS (_FAR_ *DominoTriggerChannel)(DOMINOHANDLE hDomino, UINT32 triggerLine);
	DOMINOSTATUS (_FAR_ *DominoArmChannel)(DOMINOHANDLE hDomino, UINT32 triggerLine);
	DOMINOSTATUS (_FAR_ *DominoGetBoardName)(DOMINOHANDLE hDomino, PCHAR name, UINT32 nameLength);
	DOMINOSTATUS (_FAR_ *DominoSetBoardName)(DOMINOHANDLE hDomino, PCHAR name);
} DOMTSR, _FAR_ *PDOMTSR;

#if defined(BUILD_DOMINO_DRIVER)
extern DOMTSR DomLibr;
#else
extern PDOMTSR DomLibr;
DOMINOSTATUS DominoInitTsr(void);

#define DominoStart DomLibr->DominoStart
#define DominoStop DomLibr->DominoStop
#define DominoSetImageBuffer DomLibr->DominoSetImageBuffer
#define DominoSetBufferList DomLibr->DominoSetBufferList
#define DominoSelectBuffer DomLibr->DominoSelectBuffer
#define DominoGetCurrentBuffer DomLibr->DominoGetCurrentBuffer
#define DominoReleaseImageBuffer DomLibr->DominoReleaseImageBuffer
#define DominoTransferImageFromDomino DomLibr->DominoTransferImageFromDomino
#define DominoTransferOverlayToDomino DomLibr->DominoTransferOverlayToDomino
#define DominoTransferImageToDomino DomLibr->DominoTransferImageToDomino
#define DominoCheckTransferStatus DomLibr->DominoCheckTransferStatus
#define DominoWaitTransferEnd DomLibr->DominoWaitTransferEnd
#define DominoRegisterTransferCallback DomLibr->DominoRegisterTransferCallback
#define DominoUnregisterTransferCallback DomLibr->DominoUnregisterTransferCallback
#define DominoAcquire DomLibr->DominoAcquire
#define DominoCheckAcquisitionStatus DomLibr->DominoCheckAcquisitionStatus
#define DominoWaitAcquisitionEnd DomLibr->DominoWaitAcquisitionEnd
#define DominoRegisterAcquisitionCallback DomLibr->DominoRegisterAcquisitionCallback
#define DominoUnregisterAcquisitionCallback DomLibr->DominoUnregisterAcquisitionCallback
#define DominoEnableIO DomLibr->DominoEnableIO
#define DominoWriteIO DomLibr->DominoWriteIO
#define DominoReadIO DomLibr->DominoReadIO
#define DominoSelectVideoInput DomLibr->DominoSelectVideoInput
#define DominoSelectSyncInput DomLibr->DominoSelectSyncInput
#define DominoSetInputTiming DomLibr->DominoSetInputTiming
#define DominoReleaseInputTiming DomLibr->DominoReleaseInputTiming
#define DominoActivateInputTiming DomLibr->DominoActivateInputTiming
#define DominoSelectOutputTiming DomLibr->DominoSelectOutputTiming
#define DominoDefineActions DomLibr->DominoDefineActions
#define DominoWriteGain DomLibr->DominoWriteGain
#define DominoReadGain DomLibr->DominoReadGain
#define DominoWriteOffset DomLibr->DominoWriteOffset
#define DominoReadOffset DomLibr->DominoReadOffset
#define DominoTriggerEvent DomLibr->DominoTriggerEvent
#define DominoWriteCounter DomLibr->DominoWriteCounter
#define DominoSetWaitTimeout DomLibr->DominoSetWaitTimeout
#define DominoGetImageBufferSize DomLibr->DominoGetImageBufferSize
#define DominoGetImageParameters DomLibr->DominoGetImageParameters
#define DominoGetImageParametersEx DomLibr->DominoGetImageParametersEx
#define DominoSelectInputFilter DomLibr->DominoSelectInputFilter
#define DominoCheckEventStatus DomLibr->DominoCheckEventStatus
#define DominoWaitEvent DomLibr->DominoWaitEvent
#define DominoRegisterEventCallback DomLibr->DominoRegisterEventCallback
#define DominoUnregisterEventCallback DomLibr->DominoUnregisterEventCallback
#define DominoSetLut DomLibr->DominoSetLut
#define DominoSetVisuLut DomLibr->DominoSetVisuLut
#define DominoGetVersion DomLibr->DominoGetVersion
#define DominoBoardType DomLibr->DominoBoardType
#define DominoReadPciInterval DomLibr->DominoReadPciInterval
#define DominoSaveImage DomLibr->DominoSaveImage
#define DominoLoadImage DomLibr->DominoLoadImage
#define DominoCheckStatus DomLibr->DominoCheckStatus
#define DominoSetOemKey DomLibr->DominoSetOemKey
#define DominoCheckOemKey DomLibr->DominoCheckOemKey
#define DominoCheckTrigger DomLibr->DominoCheckTrigger
#define DominoSetChannel DomLibr->DominoSetChannel
#define DominoTriggerChannel DomLibr->DominoTriggerChannel
#define DominoArmChannel DomLibr->DominoArmChannel
#define DominoGetBoardName DomLibr->DominoGetBoardName
#define DominoSetBoardName DomLibr->DominoSetBoardName

#endif		/* BUILD_DOMINO_DRIVER */

#endif		/* DOMINO_DOS16_LIBRARY */

#ifdef __cplusplus
};
#endif		/* __cplusplus */

#endif 		/* _DOMINO_ */

