#ifndef _BROADCAST_STRUCT_H_
#define _BROADCAST_STRUCT_H_

typedef union __BtsUse
{
	INT8U Data[2];
	struct {
		INT8U 					:1;		//2016-10-18	Ext3G 			:1;
		INT8U 					:1;		//2016-10-18	Wibro 			:1;
		INT8U Lte21				:1;
		INT8U Lte18				:1;
		
		INT8U Lte08				:1;
		INT8U _2G				:1;
		INT8U _3G				:1;
		INT8U 					:1;

		INT8U 					:1;
		INT8U 					:2;	
		INT8U 					:2;	

		INT8U 					:1;	
		INT8U 					:1;	
		INT8U Lte26				:1;
		
	} ;
}	__attribute__((packed)) ST_BtsUse;						// 0x0271		0x00 : 미사용, 0x01 : 사용

#ifdef NEVER	//2016-10-18
typedef union __AddOnBtsUse
{
	INT8U Data[2];
	struct {
		INT8U Ext3G 			:1;
		INT8U WiBro				:1;
		INT8U Lte21				:1;
		INT8U LteA				:1;
		
		INT8U Lte0				:1;
		INT8U _2G				:1;
		INT8U _3G				:1;
		INT8U Rs1				:1;

		INT8U Rs3				:1;
		INT8U Rs4				:1;
		INT8U Rs5				:1;		
		INT8U Rs6				:1;		

		INT8U Rs7				:1;
		INT8U Rs8				:1;		
		INT8U Rs9				:1;		
		INT8U Rs10				:1;
		
	} ;
}	__attribute__((packed)) ST_AddOnBtsUse;						// 0x1E16		0x00 : 미사용, 0x01 : 사용
#endif /* NEVER */

typedef struct __FwdDigInPwr
{
	INT8S _3G;								
	INT8S _2G;
	INT8S Lte0;								
	INT8S Lte1;	
	
	INT8S Lte0A;								
	INT8S Lte1A;								
	INT8S Lte0_21;									
	INT8S Lte1_21;	
	
	INT8S Wibro; 							
	INT8S Ext3G; 
	INT8S RS1;			
	INT8S RS2;	
	
	INT8S RS3;			
	INT8S RS4;	
		
	INT8S RS5;			
	INT8S RS6;			
} __attribute__((packed)) ST_FwdDigInPwr;						// 0xAB06		

typedef struct __MhsFwdDigInPwr
{
	INT8S _3G;								
	INT8S _2G;
	INT8S Lte08;								
	INT8S Lte18;	
	INT8S Lte21;								
	INT8S Lte26_20M;								
	INT8S Lte26_10M;									
	INT8S Wibro;	
	INT8S Ext3G; 							
	INT8S RS;			
} __attribute__((packed)) ST_MhsFwdDigInPwr;						// 0xAB96,AB97	

typedef struct __AMhsFwdDigInPwr
{
	INT8S Lte26Tx0_Sec1;	//20M
	INT8S Lte26Tx1_Sec1;	//20M
	INT8S Lte08Tx0_Sec2;
	INT8S Lte08Tx1_Sec2;
	INT8S Lte18Tx0_Sec2;
	INT8S Lte18Tx1_Sec2;
	INT8S Lte21Tx0_Sec2;
	INT8S Lte21Tx1_Sec2;
	INT8S Lte26Tx0_Sec2;	//20M
	INT8S Lte26Tx1_Sec2;	//20M
	INT8S Lte26Tx0_10M_Sec1;	//10M
	INT8S Lte26Tx1_10M_Sec1;	//10M
	INT8S Lte26Tx0_10M_Sec2;	//10M
	INT8S Lte26Tx1_10M_Sec2;	//10M
	INT8S Rs1;
	INT8S Rs2;
	
} __attribute__((packed)) ST_AMhsFwdDigInPwr;						// 0xAB06		


typedef struct __CdmaFAPwr
{
	INT8U _1FA[2];								
	INT8U _2FA[2];
	INT8U _3FA[2];								
	INT8U _4FA[2];								
} __attribute__((packed)) ST_CdmaFAPwr;						// 0xAB27		정수부 소수부

typedef union __SystemDateInformation
{
	INT8U Data;
	struct {
		INT8U 	Day				:4;		//0x0:월요일,0x1:화요일,0x2:수요일,0x3:목요일,0x4:금요일,0x5:토요일,0x6:일요일,		
		
		INT8U 	Holiday			:4;		//0x0:평일, 0x1:공휴일		
	} ;
} __attribute__((packed)) ST_SystemDateInformation;


typedef struct __SecSchedulingTime
{
	union {
		INT8U Data;
		struct {
			INT8U 	CutOnOff			:4;		//하위 4bit: 강제 절체 0000 : ON, 0001 : OFF
			
			INT8U 	UseNum			:4;		//상위 4bit: 적용시간 사용 숫자(0~4) -> 0인경우는 없다.
		} ;
	} ApplyNum;							

	struct{
		INT8U StartHour;
		INT8U StartMin;

		INT8U EndHour;
		INT8U EndMin;
	} ApplyTime[4];				
	
} __attribute__((packed)) ST_SecSchedulingTime;


typedef struct __SecSchedulingRoMode
{

	INT8U	NowSectorModeOnOff;				//현재 Sector Mode ( 0: On, 1: Off)
	
	union {
		INT8U Data;
		struct {
			INT8U 	NowBranchSectorMode		:4;		//현재 Branch별 운용 Sector (현재 값)
			
			INT8U 	UserSectorMode			:4;		//Sector Mode시 운용 Sector (사용자 설정값) 		
		} ;
	} Mode;						
} __attribute__((packed)) ST_SecSchedulingRoMode;				//Ro에서는 Broad로 받은 Data 자기 Brach만 구변한 Data
	
typedef union __SecSchedulingDate
{
	INT8U Data;
	struct {
		INT8U 	Weekday			:1;		//평일
		INT8U 	Saturday		:1;		
		INT8U 	Sunday			:1;		//일
		INT8U 	Holiday			:1;		//공휴일
	} ;
} __attribute__((packed)) ST_SecSchedulingDate;

typedef struct __SecSchedulingUpNodeMode
{

	INT8U	NowSectorModeOnOff;				//현재 Sector Mode ( 0: On, 1: Off)
	
	union {
		INT8U Data;
		struct {
			INT8U 	NowBranchSectorMode		:4;		//현재 Branch별 운용 Sector (현재 값)
		} ;
	} Mode[8];						//Branch 8개	
} __attribute__((packed)) ST_SecSchedulingUpNodeMode;


typedef union __RVS_PATH_SEL
{
	INT8U Data[2];
	struct {
		INT8U Br0			:1;
		INT8U Br1			:1;
		INT8U Br2			:1;
		INT8U Br3			:1;
		
		INT8U Br4			:1;
		INT8U Br5			:1;
		INT8U Br6			:1;
		INT8U 				:1;

		INT8U Br7			:1;
		INT8U Br8			:1;
	} ;
}__attribute__((packed)) ST_RVS_PATH_SEL; 	

#if 1

typedef union __QEMHSAlarmDataStr
{
	INT8U Data[19];
	struct {
		//2016-06-27	INT8U Reserved1				:8;
		INT8U Reserved0				:3;
		INT8U RefSignal_10MHz		:1;
		INT8U Reserved01			:4;	
		//
		INT8U Reserved2				:8;

		INT8U Reserved3				:8;

		INT8U Reserved4				:8;

		INT8U Reserved5				:8;

		INT8U Reserved6				:8;

		INT8U Reserved7				:8;

		INT8U Reserved8				:8;

		INT8U Reserved91			:6;
		INT8U FwdInLowLmt_3G		:1;
		INT8U Reserved92			:1;

		INT8U FwdInLowLmt_Lte21_S	:1;
		INT8U Reserved10			:7;

		INT8U Reserved11			:4;
		INT8U FwdInLowLmt_Ext3G		:1;
		INT8U Reserved12			:1;
		INT8U FwdInLowLmt_Lte21_M	:1;

	};
}__attribute__((packed))  ST_QEMHSAlarmDataStr;

typedef union __QMHS_SHSAlarmDataStr
{
	INT8U Data[22];
	struct {
		//2016-06-27	INT8U Reserved1				:8;
		INT8U Reserved0				:3;
		INT8U RefSignal_10MHz		:1;
		INT8U Reserved01			:4;	
		//	
		INT8U Reserved2				:8;

		INT8U Reserved3				:8;

		INT8U Reserved4				:8;

		INT8U Reserved5				:8;

		INT8U Reserved6				:8;

		INT8U Reserved7				:8;

		INT8U Reserved8				:8;

		INT8U Reserved9				:8;

		INT8U Reserved10			:8;
		INT8U Reserved11			:8;
		
		INT8U Reserved12			:6;
		INT8U FwdInLowLmt_3G		:1;
		INT8U Reserved13			:1;

		INT8U FwdInLowLmt_Lte21_S	:1;
		INT8U Reserved14			:7;

		INT8U Reserved15			:4;
		INT8U FwdInLowLmt_Ext3G		:1;
		INT8U Reserved16			:1;
		INT8U FwdInLowLmt_Lte21_M	:1;
	};
}__attribute__((packed))  ST_QMHS_SHSAlarmDataStr;

#endif

#if 0

typedef union __QAEMHSAlarmDataStr
{
	INT8U Data[19];
	struct {
		INT8U Reserved1				:8;
	
		INT8U Reserved2				:8;

		INT8U Reserved3				:8;

		INT8U Reserved4				:8;

		INT8U Reserved5				:8;

		INT8U Reserved6				:8;

		INT8U Reserved7				:8;

		INT8U Reserved8				:8;

		INT8U FwdInLowLmt_Lte21_S_Sec2	:1;	// 0
		INT8U Reserved91				:1;	// 1
		INT8U FwdInLowLmt_Lte0A_Sec2	:1;	// 2
		INT8U Reserved92				:1;	// 3
		INT8U FwdInLowLmt_Lte0_Sec2		:1;	// 4
		INT8U Reserved93				:1; // 5
		INT8U FwdInLowLmt_Lte26_20M_S	:1; // 6
		INT8U Reserved94				:1; // 7

		INT8U FwdInLowLmt_Lte1A_Sec2	:1;	// 0
		INT8U Reserved101				:1;	// 1
		INT8U FwdInLowLmt_Lte1_Sec2		:1;	// 2
		INT8U Reserved102				:1;	// 3
		INT8U FwdInLowLmt_Lte26_20M_M		:1;	// 4
		INT8U Reserved103				:1; // 5
		INT8U FwdInLowLmt_Lte26_20M_Sec2	:1; // 6
		INT8U Reserved104				:1; // 7

		INT8U FwdInLowLmt_Lte26_10M_Sec2	:1;	// 0
		INT8U Reserved111					:1;	// 1
		INT8U FwdInLowLmt_Lte26_10M_S  	:1; // 2
		INT8U Reserved112					:1;	// 3
		INT8U FwdInLowLmt_Lte26_20M_M_Sec2		:1;	// 4
		INT8U Reserved113					:1; // 5
		INT8U FwdInLowLmt_Lte21_M_Sec2		:1; // 6
		INT8U Reserved114					:1; // 7

		INT8U Reserved121					:1;	// 0
		INT8U Reserved122					:1;	// 1
		INT8U Reserved123  					:1; // 2
		INT8U Reserved124					:1;	// 3
		INT8U FwdInLowLmt_Lte26_10M_M_Sec2	:1;	// 4
		INT8U Reserved125					:1; // 5
		INT8U FwdInLowLmt_Lte26_10M_M		:1; // 6
		INT8U Reserved126					:1; // 7

	};
}__attribute__((packed))  ST_QAEMHSAlarmDataStr;

typedef union __QAMHS_ASHSAlarmDataStr
{
	INT8U Data[22];
	struct {
		INT8U Reserved1				:8;
	
		INT8U Reserved2				:8;

		INT8U Reserved3				:8;

		INT8U Reserved4				:8;

		INT8U Reserved5				:8;

		INT8U Reserved6				:8;

		INT8U Reserved7				:8;

		INT8U Reserved8				:8;

		INT8U Reserved9				:8;

		INT8U Reserved10			:8;
		INT8U Reserved11			:8;

		INT8U FwdInLowLmt_Lte21_S_Sec2	:1;	// 0
		INT8U Reserved91				:1;	// 1
		INT8U FwdInLowLmt_Lte0A_Sec2	:1;	// 2
		INT8U Reserved92				:1;	// 3
		INT8U FwdInLowLmt_Lte0_Sec2		:1;	// 4
		INT8U Reserved93				:1; // 5
		INT8U FwdInLowLmt_Lte26_20M_S	:1; // 6
		INT8U Reserved94				:1; // 7

		INT8U FwdInLowLmt_Lte1A_Sec2	:1;	// 0
		INT8U Reserved101				:1;	// 1
		INT8U FwdInLowLmt_Lte1_Sec2		:1;	// 2
		INT8U Reserved102				:1;	// 3
		INT8U FwdInLowLmt_Lte26_20M_M		:1;	// 4
		INT8U Reserved103				:1; // 5
		INT8U FwdInLowLmt_Lte26_20M_Sec2	:1; // 6
		INT8U Reserved104				:1; // 7

		INT8U FwdInLowLmt_Lte26_10M_Sec2	:1;	// 0
		INT8U Reserved111					:1;	// 1
		INT8U FwdInLowLmt_Lte26_10M_S  	:1; // 2
		INT8U Reserved112					:1;	// 3
		INT8U FwdInLowLmt_Lte26_20M_M_Sec2		:1;	// 4
		INT8U Reserved113					:1; // 5
		INT8U FwdInLowLmt_Lte21_20M_M_Sec2		:1; // 6
		INT8U Reserved114					:1; // 7

		INT8U Reserved121					:1;	// 0
		INT8U Reserved122					:1;	// 1
		INT8U Reserved123  					:1; // 2
		INT8U Reserved124					:1;	// 3
		INT8U FwdInLowLmt_Lte26_10M_M_Sec2	:1;	// 4
		INT8U Reserved125					:1; // 5
		INT8U FwdInLowLmt_Lte26_10M_M		:1; // 6
		INT8U Reserved126					:1; // 7


	};
}__attribute__((packed))  ST_QAMHS_ASHSAlarmDataStr;

#endif

#if 1

#define EIMHS_ALM_CNT		24
#define IMHS_ALM_CNT		28

typedef union __QEiMHSAlarmDataStr
{
	INT8U Data[EIMHS_ALM_CNT];
	struct {
		//0
		INT8U 							:3;
		INT8U RefSignal_10MHz			:1;
		INT8U 							:4;	
		// 1
		INT8U 							:8;
		// 2
		INT8U 							:8;
		// 3									//2017-01-24 tnl
		INT8U LocalFail_2G				:1;
		INT8U 							:3;
		INT8U LocalFail_3G				:1;
		INT8U 							:3;
		// 4
		INT8U 							:8;
		// 5	
		INT8U 							:8;
		// 6
		INT8U 							:8;
		// 7	
		INT8U 							:8;
		// 8									//2017-01-24 tnl
		INT8U LocalFail_Lte26_20M		:1;
		INT8U 							:7;
		// 9
		INT8U 							:8;
		// 10
		INT8U 							:8;
		//11
		INT8U FwdInLowLmt_Ext3G			:1;	// 0
		INT8U 							:1;	// 1
		INT8U FwdInLowLmt_Wibro			:1;	// 2
		INT8U 							:1;	// 3
		INT8U FwdInLowLmt_2G			:1;	// 4
		INT8U 							:1; // 5
		INT8U FwdInLowLmt_3G			:1; // 6
		INT8U 							:1; // 7
		//12
		INT8U FwdInLowLmt_Lte18_M		:1;	// 0
		INT8U 							:1;	// 1
		INT8U FwdInLowLmt_Lte18_S		:1;	// 2
		INT8U 							:1;	// 3
		INT8U FwdInLowLmt_Lte08_M		:1;	// 4
		INT8U 							:1; // 5
		INT8U FwdInLowLmt_Lte08_S		:1; // 6
		INT8U 							:1; // 7
		//13
		INT8U 							:1;	// 0
		INT8U 							:1;	// 1
		INT8U 							:1;	// 2
		INT8U 							:1;	// 3
		INT8U FwdInLowLmt_Lte21_M		:1;	// 4
		INT8U 							:1; // 5
		INT8U FwdInLowLmt_Lte21_S		:1; // 6
		INT8U 							:1; // 7
		//14
		INT8U FwdInLowLmt_Lte26_10M_M	:1;	// 0
		INT8U 							:1;	// 1
		INT8U FwdInLowLmt_Lte26_10M_S	:1;	// 2
		INT8U 							:1;	// 3
		INT8U FwdInLowLmt_Lte26_20M_M	:1;	// 4
		INT8U 							:1; // 5
		INT8U FwdInLowLmt_Lte26_20M_S	:1; // 6
		INT8U 							:1; // 7
	};
}__attribute__((packed))  ST_QEiMHSAlarmDataStr;

typedef union __QiMHS_AiHSAlarmDataStr
{
	INT8U Data[IMHS_ALM_CNT];
	struct {
		//0
		INT8U 							:3;
		INT8U RefSignal_10MHz			:1;
		INT8U 							:4;	
		// 1
		INT8U 							:8;
		// 2
		INT8U 							:8;
		// 3
		INT8U 							:8;
		// 4
		INT8U 							:8;
		// 5
		INT8U 							:8;
		// 6
		INT8U 							:8;
		// 7									//2017-01-24 tnl
		INT8U LocalFail_2G				:1;
		INT8U 							:3;
		INT8U LocalFail_3G				:1;
		INT8U 							:3;
		// 8
		INT8U 							:8;
		// 9
		INT8U 							:8;
		//10
		INT8U 							:8;
		//11
		INT8U 							:8;
		//12									//2017-01-24 tnl
		INT8U LocalFail_Lte26_20M		:1;
		INT8U 							:7;
		//13
		INT8U 							:8;
		//14
		INT8U 							:8;
		//15
		INT8U FwdInLowLmt_Ext3G			:1;	// 0
		INT8U 							:1;	// 1
		INT8U FwdInLowLmt_Wibro			:1;	// 2
		INT8U 							:1;	// 3

		INT8U FwdInLowLmt_2G			:1;	// 4
		INT8U 							:1; // 5
		INT8U FwdInLowLmt_3G			:1; // 6
		INT8U 							:1; // 7
		//16
		INT8U FwdInLowLmt_Lte18_M		:1;	// 0
		INT8U 							:1;	// 1
		INT8U FwdInLowLmt_Lte18_S		:1;	// 2
		INT8U 							:1;	// 3

		INT8U FwdInLowLmt_Lte08_M		:1;	// 4
		INT8U 							:1; // 5
		INT8U FwdInLowLmt_Lte08_S		:1; // 6
		INT8U 							:1; // 7
		//17
		INT8U 							:1;	// 0
		INT8U 							:1;	// 1
		INT8U 							:1;	// 2
		INT8U 							:1;	// 3

		INT8U FwdInLowLmt_Lte21_M		:1;	// 4
		INT8U 							:1; // 5
		INT8U FwdInLowLmt_Lte21_S		:1; // 6
		INT8U 							:1; // 7
		//18
		INT8U FwdInLowLmt_Lte26_10M_M	:1;	// 0
		INT8U 							:1;	// 1
		INT8U FwdInLowLmt_Lte26_10M_S	:1;	// 2
		INT8U 							:1;	// 3

		INT8U FwdInLowLmt_Lte26_20M_M	:1;	// 4
		INT8U 							:1; // 5
		INT8U FwdInLowLmt_Lte26_20M_S	:1; // 6
		INT8U 							:1; // 7
	};
}__attribute__((packed))  ST_QiMHS_AiHSAlarmDataStr;

#endif



typedef struct __TopologeStr
{
	INT8U NodeSubID[3];
	INT8U NodeFrameID[3];
	INT8U UpNodeFrameID[3];
	INT8U DownNodeFrameID[3];
	INT8U ConnectInfo;
	INT8U NodeNameLen;
	INT8U NodeName[NODE_NAME_LEN];

} __attribute__((packed)) ST_TopologeStr;

typedef struct __TopologeBoradStr
{
//	struct{
		INT8U  RecvData[TOPOLOG_DATA_LEN];
		INT16U RecvLen;
		INT8U  RecvFlag;

		INT8U  SendData[TOPOLOG_DATA_LEN];
		INT16U SendLen;
//	} DonorNode[];
} __attribute__((packed)) ST_TopologeBoradStr;

typedef struct __DELAY_OFFSET
{
	INT16U DnrSysRfuOffset[PATH_TYPE_MAX];				// Dnr System Delay, Lte2.6은 20M, 		Sys+RFU
	INT16U DnrSysRfuOffset_10M[PATH_TYPE_MAX];			// Dnr System Delay, Lte2.6 10M Only	Sys+RFU
	INT16U DnrCasOffset[PATH_TYPE_MAX];					// Dnr Cascade Offset 0xAB6A??			
	INT16U DnrCasOffset_10M[PATH_TYPE_MAX];				// Dnr Cascade Offset 0xAB6A??			

	INT16U DnrSysRfuOffsetValid;						// Dnr Sys+RFU Offset Valid, TRUE = OK.
	INT16U DnrSysRfuOffsetValid_10M;					// Dnr Sys+RFU Offset Valid, TRUE = OK.

	INT16U DnrCasOffsetValid;							// Dnr Cascade Offset Valid, TRUE = OK.
	INT16U DnrCasOffsetValid_10M;						// Dnr Cascade Offset Valid, TRUE = OK.


	INT16U RmtDigAmpOffset[PATH_TYPE_MAX];				// Dig+Amp Delay, Lte2.6 20M		
	INT16U RmtDigAmpOffset_10M[PATH_TYPE_MAX];			// Dig+Amp Delay, Lte2.6 10M Only	


	INT16U RmtCasOffset[PATH_TYPE_MAX];					// 0xAB6A??	
	INT16U RmtCasOffset_10M[PATH_TYPE_MAX];				// 0xAB6A??	

	INT16U GuiDelaySet;									// GUI Delay 설정값 

	INT16U RmtDigAmpOffsetValid;						// Rmt Dig,Amp Offset Valid, TRUE = OK.
	INT16U RmtDigAmpOffsetValid_10M;					// Rmt Dig,Amp Offset Valid, TRUE = OK.








#ifdef NEVER



	INT16U DnrCasAmhs_Mhs_Amhs_Low[PATH_TYPE_MAX];					//0xAB6A			//기존 Donnor에서 대용량 장비 Cascade Offset
	INT16U DnrCasAmhs_Mhs_Amhs_Up[PATH_TYPE_MAX];					//0xAB6B			//대용량 장비에 연결 시 ARO는 자동 Delay 보정에서 필요 없음. 
	INT16U DnrCasAmhs_Mhs_In[PATH_TYPE_MAX];						//0xAB6C			//기존 Donoer 서비스의 Donor(대용량) Cacade Offset
	INT16U RmtCasAro_Mhs_In[PATH_TYPE_MAX];							//0xAB6D			//기존 Donoer 서비스의 ARO Cacade Offset
	INT16U RmtCasAro_Qro_Mhs_In[PATH_TYPE_MAX];						//0xAB6E			//기존 Donoer 서비스의 ARO-QRO Cacade Offset
	INT16U DnrCasAmhs_Amhs_In[PATH_TYPE_MAX];						//0xAB79			//대용량 장비 서비스의 대용량 MHS Cascade Offset
	INT16U RmtCasAro_AMhs_In[PATH_TYPE_MAX];						//0xAB7A			//대용량 장비 서비스의 ARO Cascade Offset
	INT16U RmtCasAro_Qro_AMhs_In[PATH_TYPE_MAX];					//0xAB7B			//대용량 장비 서비스의 ARO->QRO Cascade Offset

	//2016-08-09	INT8S  Tx1DelayOffset;

	//2016-03-03
	INT16U DnrMhsCascaDelay[PATH_TYPE_MAX];					//0xAB36 , 4',4''

	//2016-05-24
	INT16U DnrCasAmhs_Amhs_In_10M[PATH_TYPE_MAX];					//0xAB79			//대용량 장비 서비스의 대용량 MHS Cascade Offset
	INT16U RmtCasAro_AMhs_In_10M[PATH_TYPE_MAX];					//0xAB7A			//대용량 장비 서비스의 ARO Cascade Offset
	INT16U RmtCasAro_Qro_AMhs_In_10M[PATH_TYPE_MAX];				//0xAB7B			//대용량 장비 서비스의 ARO->QRO Cascade Offset

	
#endif /* NEVER */
} __attribute__((packed)) ST_DELAY_OFFSET;	

typedef struct __MHS_DELAY_STR
{
	ST_MHS_DELAY_DATA	Mhs[PATH_TYPE_MAX];		//0xAB69
} __attribute__((packed)) ST_MHS_DELAY_STR;	

typedef struct __AMHS_DELAY_STR
{
	//Dnr
	ST_iMHS_DELAY_DATA		iMhs[PATH_TYPE_MAX];				//0xABA5
	ST_iMHS_CAS_DELAY_DATA	iMhsCasOffset[PATH_TYPE_MAX];		//0xABA6
	ST_iMHS_CAS_DELAY_DATA	iRoCasOffset[QMHS_BR_MAX][(QRO_MAX*2)][PATH_TYPE_MAX];		//0xABA7	(QRO_MAX*2) = Ring			//대용량 장비 서비스의 ARO Cascade Offset

	INT8U DelayMeasureRo[QMHS_BR_MAX][(QRO_MAX*2)][2][2];						// 0xACB0		//0: Delay 측정값 Br Ext.0 (하위 ARO), 1: Delay 측정값 Br Ex. 1 (하위 QRO)

	
} __attribute__((packed)) ST_iMHS_DELAY_STR;		



typedef struct __MHS_CASCAD_DELAY
{
	ST_MHS_CAS_DELAY_DATA	Mhs[PATH_TYPE_MAX];		//0xAB69
} __attribute__((packed)) ST_MHS_CASCAD_DELAY;	

typedef struct __UpnodeBroadStr
{
//	__QEMHSAlarmDataStr Flag;				
//	__QEMHSAlarmDataStr QEMHSAlm;	
#ifdef NEVER
	ST_QEMHSAlarmDataStr QEMHSFlag;
	ST_QEMHSAlarmDataStr QEMHSAlm;

	ST_QMHS_SHSAlarmDataStr QMHSFlag;
	ST_QMHS_SHSAlarmDataStr QMHSAlm;

	ST_QMHS_SHSAlarmDataStr QSHSFlag;
	ST_QMHS_SHSAlarmDataStr QSHSAlm;

	ST_QAEMHSAlarmDataStr QAEMHSFlag;
	ST_QAEMHSAlarmDataStr QAEMHSAlm;

	ST_QAMHS_ASHSAlarmDataStr QAMHSFlag;
	ST_QAMHS_ASHSAlarmDataStr QAMHSAlm;

	ST_QAMHS_ASHSAlarmDataStr QASHSFlag;
	ST_QAMHS_ASHSAlarmDataStr QASHSAlm;	
#endif /* NEVER */


	ST_QEiMHSAlarmDataStr QEiMHSFlag;
	ST_QEiMHSAlarmDataStr QEiMHSAlm;

	ST_QiMHS_AiHSAlarmDataStr QiMHSFlag;
	ST_QiMHS_AiHSAlarmDataStr QiMHSAlm;

	ST_QiMHS_AiHSAlarmDataStr QiSHSFlag;
	ST_QiMHS_AiHSAlarmDataStr QiSHSAlm;

	INT8U Manufacture;							// 0x0100
	INT8U RepeaterType[2];						// 0x0102		//2016-05-24


//	INT8U EmhsMhsShsHubSumAlarm;	// 0xAB17		//0x00:Normal, 0x01:SUM_Alarm
//	INT8U AddOnEmhsMhsShsHubSumAlarm;	// 0xAB52		//0x00:Normal, 0x01:SUM_Alarm
	INT8U iEmhsMhsShsHubSumAlarm;	// 0xAB9B		//0x00:Normal, 0x01:SUM_Alarm
	INT8U EvdoFaLdOnOff[3];			// 0x0254	1Byte : 1FA ~ 7FA (Bit6 ~ Bit0),2Byte : 8FA ~ 14FA (Bit6 ~ Bit0),3Byte : 15FA ~ 20FA (Bit6 ~ Bit1),상위 Bit에서 하위 Bit 순서, Bit가 1이면 Off, 0이면 O, CDMA 신호 중 Location Detecter 기준 FA 번호,CW2-Metro는 1 ~ 12 FA, 20FA만 활성화
	INT8U RefSignalType;			// 0x0240

	ST_BtsUse BtsUse;				// 0x0271		0x00 : 미사용, 0x01 : 사용
//2016-07-28	ST_AddOnBtsUse AddOnBtsUse;		// 0x1E16		0x00 : 미사용, 0x01 : 사용


	INT8U FA_3G[4]; 				// 0x096E	Bit 
	INT8U FA_2G[6]; 				// 0x095D	Bit 	
	INT8U FA_WiBro0[2]; 			// 0x1013	1 Byte (Fwd) : 1FA ~ 3FA (Bit 6 ~ Bit 4),2 Byte (Rvs) : 1FA ~ 3FA (Bit6 ~ Bit4) 
	INT8U FA_Ext3G[4];				// 0x1D28	Bit 

	INT8U BandSelect_Lte08;			// 0x1042	0x00 : 5 MHz_R,0x01 : 10 MHz_R,0x02 : 5 MHz_L,0x03 : 10 MHz_L,0x04 : 15 MHz,0x05 : Bypass,0x06 : LTE Off
	INT8U BandSelect_Lte18; 			// 0x1D29	0x00 : 20R, 0x01 : 20L 
	INT8U BandSelect_Wibro;			// 0x1D43
	INT8U BandSelect_Lte21;			// 0x1D6F
	INT8U BandSelect_Lte26;			// 0x1D70


	INT8S Rvs0OutPwr_3G[2]; 		// 0x0623
	INT8S Rvs1OutPwr_3G[2]; 		// 0x0643

	INT8S Rvs0OutPwr_2G[2];			// 0x0629
	INT8S Rvs1OutPwr_2G[2];			// 0x0645

	INT8S Rvs0OutPwr_Lte08[2];		// 0x0666
	INT8S Rvs1OutPwr_Lte08[2];		// 0x1C52

	INT8S RvsOutPwr_Wibro0[2];		// 0x064B
	INT8S RvsOutPwr_Wibro1[2];		// 0x064D
	
	INT8S Rvs0OutPwr_Lte18[2];		// 0x1C6E	//2013-11-11
	INT8S Rvs1OutPwr_Lte18[2];		// 0x1C70	//2013-11-11

	INT8S Rvs0OutPwr_Ext3G[2];		// 0x1C32
	INT8S Rvs1OutPwr_Ext3G[2];		// 0x1C35
	
	INT8S Rvs0OutPwr_Lte21[2];		// 0x2800
	INT8S Rvs1OutPwr_Lte21[2];		// 0x2801

	ST_RVS_PATH_SEL RvsPathSel_3G;			// 0x1C4C		0 : Main, 1 : Div	
	ST_RVS_PATH_SEL RvsPathSel_2G;			// 0x2875		0 : Main, 1 : Div	
	ST_RVS_PATH_SEL RvsPathSel_WiBro;		// 0x2D1F		0 : Main, 1 : Div	
	ST_RVS_PATH_SEL RvsPathSel_Lte08;		// 0x2D20		0 : Main, 1 : Div	
	ST_RVS_PATH_SEL RvsPathSel_Lte18;		// 0x2D21		0 : Main, 1 : Div	
	ST_RVS_PATH_SEL RvsPathSel_Lte21;		// 0x2D22		0 : Main, 1 : Div	
	ST_RVS_PATH_SEL RvsPathSel_Lte26_20M;	// 0x2D23		0 : Main, 1 : Div	
	ST_RVS_PATH_SEL RvsPathSel_Lte26_10M;	// 0x2D24		0 : Main, 1 : Div	



//	ST_FwdDigInPwr FwdDigInPwr;		// 0xAB06		Value(Signed Char) * 2

	ST_MhsFwdDigInPwr Fwd0DigInPwr;		// 0xAB96		Value(Signed Char) * 2
	ST_MhsFwdDigInPwr Fwd1DigInPwr;		// 0xAB97		Value(Signed Char) * 2

	ST_CdmaFAPwr CdmaFAPwr;				// 0xAB27		정수부 소수부


	ST_SYSTIME Systemdatetime;			// 0x1911
	ST_SystemDateInformation SystemDateInformation;		//0xAB3C System Date 요일정보

	INT8U SeverIP[4];			//0x1E20

	//////////////////////////////////////////////////////////////////////////////////
	//Delay
	//??
	//////////////////////////////////////////////////////////////////////////////////

	//Install
	//EMHS는 MHS에서 처리.
	//0x113D, ADD ON 


	INT8U RoInstallCnt;					// 0xA615		//RO 설치 수


	INT8U Rvs0Attn_3G;					//0x0602
	INT8U Rvs1Attn_3G;					//0x0603

	INT8U Rvs0Attn_2G;					//0x060E
	INT8U Rvs1Attn_2G;					//0x0611

	INT8U Rvs0Attn_WI;					//0x0614
	INT8U Rvs1Attn_WI;					//0x0615

	INT8U Rvs0Attn_Lte08;				//0x0664
	INT8U Rvs1Attn_Lte08;				//0x0673

	INT8U Rvs0Attn_Ext3G;				//0x1C34
	INT8U Rvs1Attn_Ext3G;				//0x1C37

	INT8U Rvs0Attn_Lte18;				//0x0678		//2013-11-11
	INT8U Rvs1Attn_Lte18;				//0x0679		//2013-11-11

	INT8U Rvs0Attn_Lte21; 	 			//0x2810
	INT8U Rvs1Attn_Lte21; 	 			//0x2811

#ifdef NEVER
	ST_ROLINKSTS RoLinkSts;				// 0xAC14
	ST_ROLINKSTS AddOnRoLinkSts;		// 0xAC98

	ST_ROLINKSTS AmhsQroLinkSts;		// 0xAB5A
	ST_ROLINKSTS AmhsAroLinkSts;		// 0xAB5B
#endif /* NEVER */

	INT8U NodeType; 	 				//0x0279


	INT8U BipAlarmCnt;					// 0x114A	1~10회 유지시 알람 보고, 최상위 장비에서만 제어 가능
	INT8U BipSumTime[2];				// 0x114B	1~1000Sec, 최상위 장비에서만 제어 가능
	INT8U EBER; 						// 0x114C	0x00 : 10-5  (50000),0x01 : 10-6  (5000),0x02 : 10-7  (500),0x03 : 10-8  (50),0x04 : 10-9  (5), 최상위 장비에서만 제어 가능
#ifdef NEVER
	INT8U SectorSchedulingMode;					// 0x0822
	ST_SecSchedulingTime SectorSchTime;			// 0x0823		최상위 장비에서 제어함.
	ST_SecSchedulingDate SectorSchDate;			// 0x0824		최상위 장비에서 제어함.
	ST_SecSchedulingUpNodeMode SectorSchLte; 	// 0x0825
	ST_SecSchedulingUpNodeMode SectorSchLteA;	// 0x0826
#endif /* NEVER */

	ST_FW_UPDATE_SYSTIME FW_Update_Time;		// 0xAE01		1st Byte : Download Target,  0x00 : Normal Operation,  0x01 : All Node,  0x02 : Branch,  0x03 : ID,2nd ~ 4rd Byte : Downlaod File 전송 Node ID  : 최상위 Node에서 이미지를 전송하는 Node의 Sub ID
	ST_DL_INFOR DownloadInformation;			// 0xAE05		1st Byte : Download Target,  0x00 : Normal Operation,  0x01 : All Node,  0x02 : Branch,  0x03 : ID,2nd ~ 4rd Byte : Downlaod File 전송 Node ID  : 최상위 Node에서 이미지를 전송하는 Node의 Sub ID
	INT8U DownloadStateTopNode;					// 0xAE06		0x00 : Normal Operation,0x01 : State1. 0x02 : State2. ,0x03 : State3. 
	ST_DL_STATE_BR DownloadStateBr;				// 0xAE07		1st Byte : Br#1 Downlaod State,…,8rd Byte : Br#8 Downlaod State,9rd Byte : Reserved, 0x00 : Normal Operation,0x01 : State1. 0x02 : State2. ,0x03 : State3. 

#if 0
	INT8U GuiID[11];					// 0xA086		default : skt
	INT8U GuiPassWord[11];				// 0xA087		default : skt123qwe
#endif

	INT8U Pci_Lte08[2];			// 0x1E41	
	INT8U Pci_Lte18[2];			// 0x1E42	
	INT8U Pci_Lte21[2];			// 0x1E43	
	INT8U Psc_3G[2];			// 0x1E44, PSC 정보

#ifdef NEVER
	INT8U Pci_Lte800_Sec2[2];		// 0x1E4B	
	INT8U Pci_Lte1_8_Sec2[2];		// 0x1E4C	
	INT8U Pci_Lte2_1_Sec2[2];		// 0x1E4D	
	INT8U Pci_3G_Sec2[2];			// 0x1E4E, PSC 정보
#endif /* NEVER */
	///////////////// AMHS ////////////////////////////////
	ST_AMhsFwdDigInPwr 	AMhsFwdDigInPwr;	//0xAB06
	
	INT8S Rvs0OutPwr_Lte26_20M[2];			// 0x2802
	INT8S Rvs1OutPwr_Lte26_20M[2];			// 0x2803
	
	INT8S Rvs0OutPwr_Lte26_10M[2];			// 0x2D00
	INT8S Rvs1OutPwr_Lte26_10M[2];			// 0x2D01
	
	INT8U Rvs0Attn_Lte26_10M; 	 			// 0x2D08
	INT8U Rvs1Attn_Lte26_10M; 	 			// 0x2D09

	INT8U Rvs0Attn_Lte26_20M; 	 			//0x2812
	INT8U Rvs1Attn_Lte26_20M; 	 			//0x2813

	INT8U Rvs0Attn_Lte26_Sec2; 	 	//0x2816
	INT8U Rvs1Attn_Lte26_Sec2; 	 	//0x2817

//	ST_InstallStsStr AmhsQroInstallInformation;		// 0xAB58		//AMHS-RO
//	ST_InstallStsStr AmhsAroInstallInformation;		// 0xAB59		//AMHS-ARO
	ST_InstallStsStr 		iRoInstallInformation;						// 0xAB9A	iMHS,iRO
	ST_TREESTS 				iTreeSts;									// 0xAB9C		
	ST_ROLINKSTS 			iRoLinkSts;		// 0xACB4


//2016-01-26	INT8U DelayMeasureVal[6];			// 0xA1F6		범위 : 0 ~ 24000 = 0 ~ 240usec/0.01usec,순수 구간 측정 Delay (왕복 구간)
	INT8U DelayMeasureVal_Mhs_Amhs[6];			// 0xA1F6		범위 : 0 ~ 24000 = 0 ~ 240usec/0.01usec,순수 구간 측정 Delay (왕복 구간)
	//iMHS Delay
	INT8U DelayMeasureBr[QMHS_BR_MAX][2];	// 0xAB5C

	ST_iMHS_DELAY_STR	iMhsDelaySts;

	//2016-05-24
	INT8U Pci_Lte26_20M[2];					// 0x1E54	
	INT8U Pci_Lte26_20M_Sec2[2];				// 0x1E55	
	INT8U Pci_Lte26_10M[2];					// 0x1E5B
	INT8U Pci_Lte26_10M_Sec2[2];				// 0x1E5C	

	INT8U DelaySet_Lte08[2];					// 0x0D43	범위:0~1200=0~120us /0.1usec
	INT8U DelaySet_Lte18[2];					// 0x201C	범위:0~1200=0~120us /0.1usec	//2013-11-11
	INT8U DelaySet_Lte21[2];					// 0x201F	범위:0~1200=0~120us /0.1usec	
	INT8U DelaySet_Lte26[2];					// 0x2020	범위:0~1200=0~120us /0.1usec	

	
} __attribute__((packed)) ST_UpnodeBroadStr;

#if 0
typedef struct __QHUBBroadStr
{
	//__QHUBAlarmDataStr Flag;				
	//__QHUBAlarmDataStr QHUBAlm;		

	INT8U EmhsMhsShsHubSumAlarm;		// 0xAB17		//0x00:Normal, 0x01:SUM_Alarm
	INT8U AddOnEmhsMhsShsHubSumAlarm;	// 0xAB52		//0x00:Normal, 0x01:SUM_Alarm

	ST_ROLINKSTS RoLinkSts;				// 0xAC14
	ST_ROLINKSTS AddOnRoLinkSts;		// 0xAC98

	ST_SecSchedulingUpNodeMode SectorSchLte; 		//0x0825
	ST_SecSchedulingUpNodeMode SectorSchLteA;		//0x0826

	ST_DL_STATE_BR DownloadStateBr;				// 0xAE07		1st Byte : Br#1 Downlaod State,…,8rd Byte : Br#8 Downlaod State,9rd Byte : Reserved, 0x00 : Normal Operation,0x01 : State1. 0x02 : State2. ,0x03 : State3. 
	
} ST_QHUBBroadStr;
#endif


#endif
