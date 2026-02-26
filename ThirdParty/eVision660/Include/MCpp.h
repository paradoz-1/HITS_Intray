// MCPP.H - MULTICAM C++ API

#if !defined(__MCPP_H__)
#define __MCPP_H__

#ifdef __GNUC__
#define MCPP_API
#else
#if defined E_STATIC
#define MCPP_API
#elif defined E_DLL_EXPORT
#define MCPP_API __declspec(dllexport)
#else
#define MCPP_API __declspec(dllimport)
#endif
#endif

#include "EuresysException.h"
#include "multicam.h"


// For wrapping
#ifdef __GNUC__
typedef void (*FinalizeCallback)(int handle);
#else
typedef void (__stdcall *FinalizeCallback)(int handle);
#endif


namespace Euresys
{
	namespace MultiCam
	{
		// ********************************************************************************************
		// MultiCamObject: base class for Configuration, Board, Surface and Channel classes
		// --------------------------------------------------------------------------------

		class Surface;
		class MultiCamObject
		{
		protected:
			MCHANDLE Handle;
			virtual Surface *GetSurface(MCHANDLE Handle);
		public:
			MultiCamObject();

		public:
			MCPP_API void SetParam(MCPARAMID Param, int Value);
			MCPP_API void SetParam(MCPARAMID Param, unsigned int Value);
			MCPP_API void SetParam(MCPARAMID Param, const char *Value);
			MCPP_API void SetParam(MCPARAMID Param, double Value);
			MCPP_API void SetParam(MCPARAMID Param, Surface &Value);
			MCPP_API void SetParam(const char *Param, int Value);
			MCPP_API void SetParam(const char *Param, unsigned int Value);
			MCPP_API void SetParam(const char *Param, const char *Value);
			MCPP_API void SetParam(const char *Param, double Value);
			MCPP_API void SetParam(const char *Param, Surface &Value);

			MCPP_API void GetParam(MCPARAMID Param, int &Value);
			MCPP_API void GetParam(MCPARAMID Param, unsigned int &Value);
			MCPP_API void GetParam(MCPARAMID Param, char *Value, int MaxLength);
			MCPP_API void GetParam(MCPARAMID Param, double &Value);
			MCPP_API void GetParam(MCPARAMID Param, Surface *&Value);
			MCPP_API void GetParam(const char *Param, int &Value);
			MCPP_API void GetParam(const char *Param, unsigned int &Value);
			MCPP_API void GetParam(const char *Param, char *Value, int MaxLength);
			MCPP_API void GetParam(const char *Param, double &Value);
			MCPP_API void GetParam(const char *Param, Surface *&Value);
		};


		// ********************************************************************************************
		// Configuration class
		// -------------------

		class Configuration : public MultiCamObject
		{
      // Wrapping members
    public:
      int handle_;
      FinalizeCallback callback_;

		public:
			Configuration();
		};


		// ********************************************************************************************
		// Board class
		// -----------

		class Board : public MultiCamObject
		{
      // Wrapping members
    public:
      int handle_;
      FinalizeCallback callback_;

		public:
			Board(int Index);
		};


		// ********************************************************************************************
		// BoardList class
		// ---------------

		class BoardList
		{
      // Wrapping members
    public:
      int handle_;
      FinalizeCallback callback_;

		private:
			Board **List;
			int Count;
		public:
			BoardList();
			~BoardList();
			void Init();

		public:
			inline Board *operator[] (int DriverIndex) { return GetBoardByDriverIndex(DriverIndex); }
			MCPP_API Board *GetBoardByDriverIndex(int DriverIndex);
			MCPP_API Board *GetBoardByPciPosition(int PciPosition);
			MCPP_API Board *GetBoardByBoardName(const char *BoardName);
			MCPP_API Board *GetBoardByBoardIdentifier(const char *BoardIdentifier);
		};


		// ********************************************************************************************
		// CList: simple list class
		// ------------------------

		template <class T, int N> class CList
		{
		protected:
			int Count, AllocCount;
			T *List;

		public:
			CList();
			~CList();

			T operator[] (int Index) const { return List[Index]; }
			int GetCount() const { return Count; }
			int Add(T &Item);
		};

		template <class T, int N>
		CList<T, N>::CList()
		{
			Count = 0;
			AllocCount = 0;
			List = NULL;
		}

		template <class T, int N>
		CList<T, N>::~CList()
		{
			if (List != NULL)
				free(List);
		}

		template <class T, int N>
		int CList<T, N>::Add(T &Item)
		{
			int element = Count++;

			if (Count >= AllocCount)
			{
				AllocCount += N;
				List = (T *)realloc(List, sizeof(T) * AllocCount);
			}

			List[element] = Item;

			return element;
		}

		// ********************************************************************************************
		// Channel class
		// -------------

		struct Exception;
		class SignalInfo;
		class Callback;
		template <class T> class UserCallback;
		class Channel : public MultiCamObject
		{
      // Wrapping members
    public:
      int handle_;
      FinalizeCallback callback_;

		private:
			void GetSignalInfo(PMCSIGNALINFO mcInfo, SignalInfo *Info);
			virtual Surface *GetSurface(MCHANDLE Handle);
			CList<Surface *, 16> SurfaceList;
			int EventMax;
			Callback **Callbacks;
			bool CbReg;
			MCPP_API void RegisterCallback(Callback *cb, MCSIGNAL Signal);
		public:
			void CbRoutine(PMCSIGNALINFO mcInfo);

		public:
			MCPP_API Channel(Board *b, int Connector);
			MCPP_API Channel(Board *b, const char *Connector);
			MCPP_API ~Channel();

			MCPP_API void SetActive();
			MCPP_API void SetIdle();
			MCPP_API void Prepare();

			MCPP_API void WaitSignal(MCSIGNAL Signal, unsigned int Timeout, SignalInfo &Info);
			MCPP_API void GetSignalInfo(MCSIGNAL Signal, SignalInfo &Info);

			template <class T>
			void RegisterCallback(T *Object, void (T::*Function)(Channel &, SignalInfo &), MCSIGNAL Signal)
			{
				if (Object == NULL || Function == NULL)
				{
					Euresys::MultiCam::Exception e(MC_INTERNAL_ERROR, "Invalid callback object or function");
					throw e;
				}


				Callback *cb = new UserCallback<T>(Object, Function);
				RegisterCallback(cb, Signal);
			}
			MCPP_API void UnregisterCallback(MCSIGNAL Signal);
			MCPP_API void RegisterCallback(void *, void *, int);
		};


		// ********************************************************************************************
		// Surface class
		// -------------

		class Surface : public MultiCamObject
		{
      // Wrapping members
    public:
      int handle_;
      FinalizeCallback callback_;

		private:
			bool UserSurface;
		public:
			Surface(MCHANDLE aHandle);

		public:
			MCPP_API Surface();
			MCPP_API ~Surface();

			MCPP_API void Reserve();
			MCPP_API void Free();
		};


		// ********************************************************************************************
		// SignalInfo class
		// ----------------

		class SignalInfo
		{
      // Wrapping members
    public:
      int handle_;
      FinalizeCallback callback_;
      SignalInfo( ) 
      {
        handle_ = 0;
        callback_ = 0;
      };
		public:
			MCSIGNAL Signal;
			Surface *Surf;
		};


		// ********************************************************************************************
		// Callback class
		// --------------

		class Callback
		{
		public:
			MCPP_API virtual ~Callback() = 0;
			virtual void Run(Channel &channel, SignalInfo &info) = 0;
		};

		template <class T> class UserCallback : public Callback
		{
		private:
			T *Object;
			void (T::*Function)(Channel &channel, SignalInfo &info);

		public:
			UserCallback(T *obj, void (T::*f)(Channel &channel, SignalInfo &info)) :
			Object(obj),
			Function(f)
			{
			}
			~UserCallback()
			{
			}

			void Run(Channel &channel, SignalInfo &info)
			{
				(Object->*Function)(channel, info);
			}
		};


		// ********************************************************************************************
		// Global objects
		// --------------

		// Configuration
		extern MCPP_API Configuration Config;

		// List of boards
		extern MCPP_API BoardList Boards;

		// ********************************************************************************************
		// Exceptions
		// ----------
		struct Exception : public Euresys::Exception
		{
		private:
			  char *McDescription;

		public:
			  MCPP_API Exception(int error, const char *desc);
			  MCPP_API Exception(Exception &e);
			  MCPP_API Exception& operator=(Exception &e);
			  MCPP_API ~Exception();

			  int Error;
			  MCPP_API const char *What();
			  MCPP_API MCSTATUS GetMcStatus() { return Error; }
		};
	}
}

#endif // !defined( __MCPP_H__)
