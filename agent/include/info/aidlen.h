/****************************************/
/* Aid  DEFINITION						*/
/****************************************/


#define	Aid_RepeaterAlarm				0x0001

#define	Aid_Manufacture					0x0100
#define	Aid_Supplier					0x0101
#define	Aid_RepeaterType				0x0102
#define	Aid_SystemVer					0x0103
#define	Aid_MobileManufacture			0x0104
#define	Aid_MobileModel					0x0105
#define	Aid_MobileVer					0x0106
#define	Aid_MCUManufacture				0x0107
#define	Aid_EsnChecksum					0x0108
#define	Aid_RmtPortType					0x0109
#define	Aid_MCUSupplier					0x010A
#define	Aid_Connect						0x010B
#define	Aid_MCUSwVer					0x010C
#define	Aid_RRCU_Manufacture			0x010E
#define	Aid_RRCU_Supplier				0x010F
#define	Aid_RRCU_Type					0x0110
#define	Aid_CDMA_RRCU_Manufacture		0x0111
#define	Aid_CDMA_RRCU_Supplier			0x0112
#define	Aid_CDMA_RRCU_Type				0x0113
#define Aid_ManufactureDate				0x011B
#define Aid_DigtalBdVersion				0x011F
#define Aid_FpgaVersion1st				0x0120
#define Aid_FpgaVersion2nd				0x0121
#define Aid_HubSwVersion				0x0122
#define Aid_HubDigitalBoardVersion		0x0123
#define Aid_OduSwVersion				0x0124
#define Aid_NatManufacture				0x0125
#define Aid_NatSwVersion				0x0126
#define Aid_EaiuManufacture				0x0127
#define Aid_EaiuSwVersion				0x0128
#define Aid_RectifierManufacture		0x0129
#define Aid_RectifierSwVersion			0x012A
#define Aid_FpgaVersion3rd				0x012B
#define Aid_DAConvManufacture			0x012C
#define Aid_DAConvSupplier				0x012D
#define Aid_DAConvSystemVer				0x012E
#define Aid_DAConvDigitalVer			0x012F
#define Aid_DAConvFpgaVer				0x0130
#define Aid_SectorRepeaterType			0x0131

#define Aid_SwVer_Rcu					0x0149
#define Aid_SwVer_Dtu					0x014A
#define Aid_SwVer_Fpga1					0x014B
#define Aid_SwVer_Amp_2G_Lte08_S		0x0152
#define Aid_SwVer_Amp_Lte08_M			0x0153
#define Aid_SwVer_Amp_Lte18_S			0x0154
#define Aid_SwVer_Amp_Lte18_M			0x0155
#define Aid_SwVer_Amp_WLte21_S		 	0x0156
#define Aid_SwVer_Amp_WLte21_M 			0x0157
#define Aid_SwVer_Amp_Lte26_S			0x0158
#define Aid_SwVer_Amp_Lte26_M			0x0159
#define Aid_SwVer_Psu 					0x015A
#define Aid_SwVer_Dtu_M 				0x015B
#define Aid_SwVer_Fpga1_M 				0x015C


#define	Aid_DoorOpen					0x0200
#define	Aid_CurrentTemp					0x0201
#define	Aid_TempUpperLmt				0x0202
#define	Aid_Fan1Fail					0x0204
#define	Aid_Fan2Fail					0x0205
#define	Aid_Fan3Fail					0x0206
#define	Aid_Fan4Fail					0x0207
#define	Aid_ACFail						0x0208
#define	Aid_DCFail						0x0209
#define	Aid_StsConFail					0x020A
#define	Aid_BatteryLow					0x020B

#define	Aid_Dc1Ripple					0x020C	//2025 pncr 25-12-03
#define	Aid_Dc1Fan						0x020D	//2025 pncr 25-12-03

#define	Aid_BattInsert					0x0210
#define	Aid_OpComUse					0x0211
#define	Aid_OPCOM_Alarm					0x0212
#define	Aid_CdmaUse						0x0213
#define	Aid_WcdmaUse					0x0214
#define	Aid_Sms_Temperature				0x0215
#define	Aid_Sms_TempHighLmt				0x0216
#define Aid_BatteryType					0x0217
#define	Aid_WiBro0Use					0x0218
#define	Aid_CurAngle					0x021C
#define	Aid_FAN_Speed					0x021E
#define	Aid_WiBro1Use					0x021F
#define	Aid_CDMA_CurrentTemp			0x0220
#define	Aid_CDMA_TempHighLmt			0x0221
#define	Aid_CDMA_FanFail				0x0222
#define	Aid_C_AcFail					0x0223
#define	Aid_C_DcFail					0x0224
#define	Aid_C_BattLow					0x0225
#define	Aid_CDMA_Battery_Use			0x0226
#define	Aid_Wcdma_DoorOpen				0x0227
#define	Aid_Cdma_DoorOpen				0x0228
#define	Aid_GPS_Latitude				0x0229
#define	Aid_GPS_Longitude				0x022a
#define	Aid_GPS_Altitude				0x022b
#define	Aid_GPS_Status					0x022c
#define	Aid_GPS_LinkFail				0x022d
#define	Aid_GPS_Reset					0x022e
#define	Aid_GPS_OnOff					0x022f
#define Aid_Sms_GPS_Latitude			0x0230
#define Aid_Sms_GPS_Longitude			0x0231
#define	Aid_GPS_Use						0x0232
#define	Aid_WiOemInsert					0x0233
#define	Aid_RAU_Use						0x0234
#define	Aid_GPS_Time					0x023B
#define	Aid_FAN_Low_Speed_Start_Time	0x023C
#define	Aid_FAN_Low_Speed_End_Time		0x023D
#define	Aid_FAN_Speed_Con_OnOff			0x023E
#define	Aid_RefSignalType				0x0240
#define	Aid_WiFiMdlInsert				0x0241
#define	Aid_FAN_Low_Speed_Start_Date	0x0242
#define	Aid_FAN_Low_Speed_End_Date		0x0243

#define Aid_FanUse						0x023F			//2015-07-13


#define	Aid_OsmInsert					0x0249
//#define	Aid_FloodAlarm_A				0x024B		-> Sector Alarm 보고 용 
#define	Aid_LDMod						0x024C
#define	Aid_LDPnaOffset					0x024F
#define	Aid_LDPnbOffset					0x0250
#define	Aid_LDEcIo						0x0252
#define	Aid_Pp2sSignalSts				0x0253
#define	Aid_EvdoFaLdOnOff				0x0254
#define	Aid_LBSLDOff					0x0255
#define	Aid_LBSLDOffReason				0x0256
#define	Aid_RssiFa						0x0251
#define	Aid_MainPathOnOff_2G			0x025E
//#define	Aid_TOemInsert					0x0261
#define	Aid_TOemInsert					0x0262
#define	Aid_Lte0Use						0x0263
#define	Aid_Lte1Use						0x0264
#define	Aid_Lte08SisoUse				0x0268
#define	Aid_Lte08MimoUse				0x026B
//2013-11-11	#define	Aid_LteA1SisoUse				0x0269
//2013-11-11	#define	Aid_LteA1MimoUse				0x026C
//2013-11-11	#define	Aid_LteA2SisoUse				0x026A
//2013-11-11	#define	Aid_LteA2MimoUse				0x026D
#define	Aid_SectorModeUse				0x026F
#define	Aid_BtsUse						0x0271

#define	Aid_SectorMode_Lte				0x0276
#define	Aid_SectorMode_LteA1			0x0277
#define	Aid_SectorMode_LteA2			0x0278

//#define	Aid_SectorMode_Lte				0x0277
//#define	Aid_SectorMode_LteA1			0x0278
//#define	Aid_SectorMode_LteA2			0x0279

#define	Aid_NodeType					0x0279

#define	Aid_SectorMode_3G				0x027A
//#define	Aid_FireAlarm					0x027C		-> Sector Alarm 보고 용 
#define Aid_A_FloodAlarm                        0x024B
#define Aid_A_FireAlarm                           0x027C

#define	Aid_EAIULinkFail				0x027D
#define	Aid_RectifierAlarm				0x027F
#define	Aid_RectifierLinkFail			0x027E




#define	Aid_LD0Fail						0x0300
#define Aid_LD0Pwr						0x0301
#define Aid_LD0PwrUpperLmt				0x0302
#define Aid_LD0PwrLowerLmt				0x0303
#define Aid_LD0PwrInit					0x0304
#define Aid_LD0PwrRef					0x0305
#define	Aid_LD1Fail						0x0306
#define Aid_LD1Pwr						0x0307
#define Aid_LD1PwrUpperLmt				0x0308
#define Aid_LD1PwrLowerLmt				0x0309
#define Aid_LD1PwrInit					0x030A
#define Aid_LD1PwrRef					0x030B
#define Aid_PD0Fail						0x030C
#define Aid_PD0Pwr						0x030D
#define Aid_PD0PwrUpperLmt				0x030E
#define Aid_PD0PwrLowerLmt				0x030F
#define	Aid_PD0PwrInit					0x0310
#define	Aid_PD0PwrRef					0x0311
#define Aid_PD1Fail						0x0312
#define Aid_PD1Pwr						0x0313
#define Aid_PD1PwrUpperLmt				0x0314
#define Aid_PD1PwrLowerLmt				0x0315
#define Aid_PD1PwrInit					0x0316
#define Aid_PD1PwrRef					0x0317
#define Aid_OpticSwitch					0x0318
#define Aid_OptCompSenseLvl				0x0319
#define Aid_OptCompLmt					0x031A
#define Aid_OptLoss						0x031B
#define Aid_LDType						0x031C
#define Aid_OptLossCompFwdAttn			0x031D
#define Aid_OptLossCompRx0Attn			0x031E
#define Aid_OptLossCompRx1Attn			0x031F
#define Aid_ExtLDFail					0x0320
#define Aid_ExtLDPwr					0x0321
#define Aid_ExtLDPwrUpperLmt			0x0322
#define Aid_ExtLDPwrLowerLmt			0x0323
#define Aid_ExtLDPwrInit				0x0324
#define Aid_ExtLDPwrRef					0x0325
#define Aid_ExtPDFail					0x0326
#define Aid_ExtPD0Pwr					0x0327
#define Aid_ExtPDPwrUpperLmt			0x0328
#define Aid_ExtPD0PwrLowerLmt			0x0329
#define Aid_ExtPDPwrInit				0x032A
#define Aid_ExtPDPwrRef					0x032B
#define Aid_ExtOptLossCompRx0Attn		0x032C
#define Aid_ExtOptLossCompRx1Attn		0x032D
#define Aid_SectorSet_Brn0				0x032E
#define Aid_SectorSet_Brn1				0x032F
#define Aid_LOULDFail					0x0330
#define Aid_LOUPDFail					0x0331
#define Aid_LOUPDPwr					0x0332
#define Aid_LOUPDPwrUpperLmt			0x0333
#define Aid_LOUPDPwrLowerLmt			0x0334
#define Aid_LOUPDPwrInit				0x0335
#define Aid_LOUPDPwrRef					0x0336
#define Aid_LOUOptCompLmt				0x0337
#define Aid_LOUOptCompAttn				0x0338
#define Aid_LOURvsOptCompFail			0x0339
#define Aid_LOURvsOptCompModeOnOff		0x033A
#define Aid_LOURvsAttn					0x033B
#define Aid_FwdOptCompFail				0x033C
#define Aid_PD0RvsOptCompFail			0x033D
#define Aid_PD1RvsOptCompFail			0x033E
#define Aid_EOUPD0OptPwr				0x0340
#define Aid_EOUPD0OptPwrRef				0x0341
#define Aid_EOUPD0OptPwrLowerLmt		0x0342
#define Aid_EOUPD0RvsOptCompAttn		0x0343
#define Aid_EOUPD1OptPwr				0x0344
#define Aid_EOUPD1OptPwrRef				0x0345
#define Aid_EOUPD1OptPwrLowerLmt		0x0346
#define Aid_EOUPD1RvsOptCompAttn		0x0347
#define Aid_EOULD0Fail					0x0348
#define Aid_EOULD1Fail					0x0349
#define Aid_EOUPD0Fail					0x034A
#define Aid_EOUPD1Fail					0x034B
#define Aid_EOUPD0PwrLowFail			0x034C
#define Aid_EOUPD1PwrLowFail			0x034D
#define Aid_ExtDrvAmpFail				0x034E
#define Aid_EOUPD0OptCompModeOnOff		0x034F
#define Aid_EOUPD1OptCompModeOnOff		0x0351
#define Aid_EOUPD0OptCompFail			0x0352
#define Aid_EOUPD1OptCompFail			0x0353
#define Aid_EOUFwdOptCompFail			0x0354
#define Aid_OptFail						0x0355
#define	Aid_OtruLinkFail				0x0356
#define Aid_LD2Fail						0x0357
#define Aid_PD2Fail						0x0359
#define Aid_PD2Pwr						0x035A
#define	Aid_C_OtruLinkFail				0x035B
#define Aid_PD2PwrLowerLmt				0x035D
#define Aid_LD3Fail						0x035E
#define Aid_PD3Fail						0x0361
#define Aid_PD3Pwr						0x0362
#define Aid_PD3PwrLowerLmt				0x0363
#define Aid_DigitalAlarm0Case			0x0368
#define Aid_DigitalAlarm1Case			0x0369
#define Aid_DigitalAlarm2Case			0x036A
#define Aid_DigitalAlarm3Case			0x036B
#define Aid_BIP_Erorr0					0x0372
#define Aid_BIP_Erorr1					0x0373
#define Aid_BIP_Erorr2					0x0374
#define Aid_BIP_Erorr3					0x0375
#define Aid_PD4Fail						0x0377
#define Aid_PD4Pwr						0x0378
#define Aid_PD5Fail						0x0379
#define Aid_PD5Pwr						0x037A

#define Aid_ExtLD1Fail					0x037B
#define Aid_ExtPD1Fail					0x037C
#define Aid_ExtPD1Pwr					0x037D
#define Aid_ExtLD2Fail					0x037E
#define Aid_ExtPD2Fail					0x037F

#define	Aid_DrvFwdAmpFail_3G			0x0400
#define	Aid_DrvRvsAmpFail_3G			0x0401
#define	Aid_DrvRvsDivAmpFail_3G			0x0402
#define	Aid_LocalFail_3G				0x0403
#define	Aid_DrvFwdAmpOnOff_3G			0x0404
#define Aid_DrvRvsAmpOnOff_3G			0x0405
#define	Aid_LocalFail_2G				0x0406
#define	Aid_FA1_OnOff					0x0407
#define	Aid_FA2_OnOff					0x0408
#define	Aid_FA3_OnOff					0x0409
#define	Aid_FA4_OnOff					0x040A
#define	Aid_DrvFwdAmpFail_2G			0x040B
#define	Aid_DrvRvsAmpFail_2G			0x040C
#define	Aid_DrvRvsDivAmpFail_2G			0x040D
#define	Aid_DrvRvsAmpOnOff_2G			0x040E
#define Aid_DrvFwdAmpFail_WiBro			0x0410
#define	Aid_DrvRvsAmpFail_WiBro			0x0411
#define	Aid_DrvRvsDivAmpFail_WiBro		0x0412
#define Aid_Fwd_UDCFail_3G				0x0413
#define Aid_Rvs0_UDCFail_3G				0x0414
#define Aid_Rvs1_UDCFail_3G				0x0415
#define Aid_Fwd_UDCFail_2G				0x0416
#define Aid_Rvs0_UDCFail_2G				0x0417
#define Aid_DrvFwdAmpFail_WiBro1		0x2118//0x0418
#define Aid_LocalFail_WiBro				0x041D
#define Aid_LocalFail_WiBro1			0x041E
#define Aid_DrvRvsDivAmpOnOff_3G		0x041F
#define Aid_DrvRvsDivAmpOnOff_2G		0x0420
#define Aid_DrvRvsAmpOnOff_WiBro0		0x0421
#define Aid_DrvRvsAmpOnOff_WiBro1		0x0422	


//0x04~


#define Aid_A_RvsDivDownConverterFail_2G	0x0418
#define Aid_A_RvsDownConverterFail_2G		0x0417
#define Aid_A_RvsDivDownConverterFail_3G	0x0415
#define Aid_A_RvsDownConverterFail_3G		0x0414

#define Aid_A_FwdUpConverterFail_2G		0x0416
#define Aid_A_FwdUpConverterFail_3G		0x0413

#define Aid_A_FwdUpConverterFail_WiBro0		0x0419
#define Aid_A_RvsDownConverterFail_WiBro0		0x041A
#define Aid_A_FwdUpConverterFail_WiBro1		0x041B
#define Aid_A_RvsDownConverterFail_WiBro1		0x041C



#define Aid_Rvs0LocalFail_3G			0x0423
#define Aid_Rvs1LocalFail_3G			0x0424
#define Aid_Rvs0LocalFail_2G			0x0425
#define Aid_Rvs1LocalFail_2G			0x0426
#define Aid_Rvs0LocalFail_WiBro		0x0427
#define Aid_Rvs1LocalFail_WiBro		0x0428




#define	Aid_DrvRvsAmpOnOff_2G_Lte08_S	0x0432
#define Aid_LocalFail_2G_Lte08_S		0x0436
#define Aid_LocalFail_Lte0A1			0x0437
#define Aid_LocalFail_Lte0A2			0x0438
#define Aid_LocalFail_Lte08_M			0x0439
#define Aid_LocalFail_Lte1A1			0x043A
#define Aid_LocalFail_Lte1A2			0x043B
#define Aid_FwdAmpFail_Lte08_M 			0x0448
#define Aid_RvsAmpFail_Lte08_M			0x0449
#define Aid_RvsAmpFail_Lte0A1 			0x044B
#define Aid_RvsAmpFail_Lte1A1 			0x044D
#define Aid_RvsAmpFail_Lte0A2			0x044F
#define Aid_RvsAmpFail_Lte1A2			0x0451
#define Aid_DrvRvsAmpOnOff_Lte08_M		0x0453
#define Aid_DrvRvsAmpOnOff_LteA1		0x0455
#define Aid_DrvRvsDivAmpOnOff_LteA1		0x0457
#define Aid_DrvRvsAmpOnOff_LteA2		0x0459
#define Aid_DrvRvsDivAmpOnOff_LteA2		0x045B
#define Aid_DrvRvsAmpOnOff_Ext3G		0x0479
#define Aid_FwdAmpFail_2G_Lte08_S		0x047A
#define Aid_FwdAmpFail_Lte18_S			0x047B
#define Aid_FwdAmpFail_Lte18_M			0x047C
#define Aid_RvsAmpFail_2G_Lte08_S		0x047D

#define	Aid_FwdInPwr_3G					0x0500
#define Aid_FwdInUpperLmt_3G			0x0501
#define Aid_FwdInLowerLmt_3G			0x0502
#define	Aid_FwdCalPwr_3G_S				0x0503
#define	Aid_FwdOutUpperLmt_3G			0x0504
#define	Aid_FwdOutLowerLmt_3G			0x0505
#define	Aid_FwdOutDtuAttn_3G_S			0x0506
#define	Aid_FwdInAttn_3G				0x050A
#define	Aid_W_Over_In					0x050F

#define	Aid_FwdInPwr_2G					0x0510
#define	Aid_FwdInUpperLmt_2G			0x0511
#define	Aid_FwdInLowerLmt_2G			0x0512
#define	Aid_FwdInAttn_2G				0x0513
#define	Aid_FwdCalPwr_2G				0x0514
#define	Aid_FwdOutUpperLmt_2G			0x0515
#define	Aid_FwdOutLowerLmt_2G			0x0516
#define	Aid_FwdOutDtuAttn_2G			0x0517
#define	Aid_OverIn_2G					0x051A
#define	Aid_FwdPllAlarm_2G				0x051B
#define	Aid_FwdInPwr_WI0				0x051C
#define Aid_FwdInUpperLmt_WI0			0x051D
#define Aid_FwdInLowerLmt_WI0			0x051E
#define	Aid_FwdInAttn_WI0				0x051F
#define Aid_FwdPwr_WiBro0				0x0520
#define	Aid_FwdOutUpperLmt_WiBro0		0x0521
#define	Aid_FwdOutLowerLmt_WiBro0		0x0522
#define	Aid_FwdOutAttn_WiBro0			0x0523
#define	Aid_FwdPllAlarm_3G				0x0526
#define	Aid_FwdGainSts_3G				0x0529
#define	Aid_FwdGain_3G					0x052a
#define	Aid_FwdInPwr_WI1				0x052E
#define Aid_FwdInUpperLmt_WI1			0x052F
#define Aid_FwdInLowerLmt_WI1			0x0530
#define	Aid_FwdInAttn_WI1				0x0531
#define	Aid_FwdPwr_WiBro1				0x0532
#define	Aid_FwdOutUpperLmt_WiBro1		0x0533
#define	Aid_FwdOutLowerLmt_WiBro1		0x0534
#define	Aid_FwdOutAttn_WiBro1			0x0535
#define	Aid_W_RRFU_TxOutput				0x0536
#define	Aid_W_RRFU_TxOutHighLmt			0x0537
#define	Aid_W_RRFU_TxOutLowLmt			0x0538
#define	Aid_W_RRFU_FwdAttn				0x0539
#define	Aid_C_RRFU_TxOutput				0x053A
#define	Aid_C_RRFU_TxOutHighLmt			0x053B
#define	Aid_C_RRFU_TxOutLowLmt			0x053C
#define	Aid_C_RRFU_FwdAttn				0x053D
#define	Aid_FwdGainSts_2G				0x0542
#define	Aid_FwdGain_2G					0x0543
#define	Aid_FwdInPwr_Lte0				0x0552
#define	Aid_FwdInUpperLmt_Lte0		 	0x0553
#define	Aid_FwdInLowerLmt_Lte0			0x0554
#define	Aid_FwdInAttn_Lte0			 	0x0555
#define	Aid_FwdCalPwr_Lte08_S			0x0556
#define	Aid_FwdOutUpperLmt_Lte0		 	0x0557
#define	Aid_FwdOutLowerLmt_Lte0			0x0558
#define	Aid_FwdOutDtuAttn_Lte08_S		0x0559
#define	Aid_FwdInPwr_Lte1				0x0562
#define	Aid_FwdInUpperLmt_Lte1		 	0x0563
#define	Aid_FwdInLowerLmt_Lte1			0x0564
#define	Aid_FwdInAttn_Lte1			 	0x0565
#define	Aid_FwdPwr_Lte18_S		 		0x056C
#define Aid_FwdOutUpperLmt_Lte18_S		0x056D
#define Aid_FwdOutLowerLmt_Lte18_S		0x056E
#define	Aid_FwdOutAttn_Lte18_S			0x0570 
#define	Aid_FwdOutUpperLmt_2G_Lte08_S	0x0574
#define	Aid_FwdOutAttn_2G_Lte08_S		0x0575
#define	Aid_FwdPwr_2G_Lte08_S	 		0x0576

#define	Aid_CDMA_RRFU_FwdPwr			0x040F
#define Aid_Rvs0Gain_3G					0x0600
#define Aid_Rvs1Gain_3G					0x0601
#define Aid_Rvs0Attn_3G 				0x0602
#define Aid_Rvs1Attn_3G					0x0603
#define	Aid_W_RxGainSetting				0x0604
#define Aid_RvsOsc_3G					0x0607
#define	Aid_Rvs0Attn_2G					0x060E
#define	Aid_Rvs0Gain_2G					0x060F
#define Aid_C_RvsOscilation				0x0610
#define	Aid_Rvs1Attn_2G					0x0611
#define	Aid_Rvs1Gain_2G					0x0612
#define	Aid_RvsPllAlarm_2G				0x0613
#define Aid_Rvs0Attn_WI	 				0x0614
#define Aid_Rvs1Attn_WI 				0x0615
#define Aid_WIBRO_Rvs0InPwr 			0x0616
#define Aid_WIBRO_Rvs1InPwr 			0x0617
#define	Aid_RvsPllAlarm_3G				0x061A
#define Aid_RvsInPwr_3G					0x0620
#define Aid_RvsInUpperLmt_3G			0x0621
#define Aid_RvsInLowerLmt_3G			0x0622
#define	Aid_Rvs0OutPwr_3G				0x0623
#define	Aid_Rvs0OutUpperLmt_3G			0x0624
#define Aid_Rvs0OutLowerLmt_3G			0x0625
#define	Aid_Rvs0OutPwr_2G				0x0629
#define	Aid_Rvs0OutUpperLmt_2G			0x062A
#define	Aid_Rvs0GainBalance_3G			0x062D
#define	Aid_RvsGain_3G_S				0x062E
#define Aid_WIBRO_Rvs0Gain				0x062F
#define Aid_WIBRO_Rvs1Gain				0x0630
#define Aid_RvsOverIn_3G				0x0636
#define Aid_RvsOverIn_2G				0x063C
#define	Aid_Rvs0GainBalance_2G			0x063F
#define	Aid_RvsGain_2G_S				0x0640
#define	Aid_Rvs1OutPwr_3G				0x0643
#define	Aid_Rvs1OutUpperLmt_3G			0x0644
#define	Aid_Rvs1OutPwr_2G				0x0645
#define	Aid_Rvs1OutUpperLmt_2G			0x0646
#define	Aid_RvsDivOverIn_3G				0x0647
#define	Aid_RvsDivOverIn_2G				0x0648
#define	Aid_RvsOverIn_Wibro				0x0649
#define	Aid_Rvs1_PLL_2G					0x063A
#define	Aid_Rvs1_PLL_3G					0x063B
#define Aid_RvsOverIn_Wibro				0x0649
#define Aid_RvsOverIn_Wibro_Sector2		0x064A
#define Aid_RvsOutPwr_Wibro0			0x064B
#define Aid_RvsOutUpperLmt_WI0			0x064C
#define Aid_RvsOutPwr_Wibro1			0x064D
#define Aid_RvsOutUpperLmt_WI1			0x064E
#define Aid_Rvs1GainBalance_3G 			0x065C
#define Aid_Rvs1GainBalance_2G 			0x065D
#define Aid_Rvs0GainBalance_WiBro0 		0x065E
#define Aid_Rvs1GainBalance_WiBro1 		0x065F
#define Aid_Rvs0GainBalanceOnOff 		0x0660
#define Aid_Rvs0Attn_Lte08 				0x0664
//#define Aid_Rvs0Attn_Lte1 			0x0665
#define Aid_Rvs0OutPwr_Lte08			0x0666
#define Aid_Rvs0OutUpperLmt_Lte0		0x0667
#define Aid_Rvs0OutPwr_LT1				0x0668
#define Aid_Rvs0OutUpperLmt_Lte1		0x0669
#define Aid_RvsOverIn_2G_Lte08_S		0x066C
//#define Aid_Rvs0Gain_Lte				0x066C
#define Aid_Rvs1Gain_Lte				0x066D
#define Aid_Rvs0GainBalance_Lte			0x066E
#define Aid_Rvs1GainBalance_Lte			0x066F
#define Aid_Rvs0GainBalanceOnOff_LT		0x0670
#define Aid_Rvs1Attn_Lte08 				0x0673
#define Aid_RvsGain_Lte08_S				0x0677
#define Aid_Rvs0Attn_Lte18				0x0678
#define Aid_Rvs1Attn_Lte18				0x0679

#define Aid_RvsGain_Lte18_S				0x067D
#define	Aid_FwdAmpOvrPwrFail_3G			0x0700
#define	Aid_FwdAmpHighTempFail_3G		0x0701
#define	Aid_FwdAmpVSWRFail_3G			0x0702
#define	Aid_Loop_Alarm					0x0703
#define	Aid_FwdAmpOnOff_3G				0x0706		
#define	Aid_AmpManufacture_3G			0x0707
#define	Aid_AmpCapability_3G			0x0708
#define	Aid_AmpSerial_3G				0x0709
#define	Aid_AmpSwVer_3G					0x070A
#define	Aid_AmpReset_3G					0x070B
#define	Aid_FwdAmpLinkFail_3G			0x070C
#define	Aid_FwdAmpDCFail_3G				0x070D
#define Aid_SystemOnOff					0x070E
#define	Aid_AmpOffCase_3G				0x070F
#define	Aid_FwdAmpDeviceFail_3G			0x0710
#define	Aid_FwdAmpOvrPwrFail_2G 		0x0711
#define	Aid_FwdAmpHighTempFail_2G		0x0712
#define	Aid_FwdAmpVSWRFail_2G			0x0713
#define	Aid_FwdAmpOnOff_2G				0x0715
#define	Aid_AmpManufacture_2G			0x0716
#define	Aid_AmpCapability_2G			0x0717
#define	Aid_AmpOffCase_2G				0x0718
#define	Aid_WCDMA_SerialNo				0x0719
#define	Aid_C_Loop_Alarm				0x071A
#define	Aid_FwdAmpDeviceFail_2G			0x071B
#define	Aid_AmpReset_2G 				0x071C
#define	Aid_FwdAmpLinkFail_2G			0x071D
#define	Aid_FwdAmpDCFail_2G				0x071E
#define	Aid_AmpSerial_2G				0x071F
#define	Aid_AmpSwVer_2G					0x0720
#define	Aid_FwdAmpOvrPwrFail_Wibro0		0x0721
#define	Aid_FwdAmpHighTempFail_Wibro0	0x0722
#define	Aid_FwdAmpVSWRFail_Wibro0		0x0723
#define	Aid_FwdAmpOnOff_Wibro			0x0725
#define	Aid_AmpManufacture_WiBro0		0x0726
#define	Aid_AmpCapability_WiBro0		0x0727
#define	Aid_AmpOffCase_WiBro0			0x0728
#define	Aid_FwdAmpDeviceFail_Wibro0		0x072A
#define	Aid_FwdAmpLinkFail_Wibro0		0x072C
#define Aid_AmpReset_Wibro				0x072B
#define	Aid_FwdAmpDCFail_Wibro0			0x072D
#define	Aid_AmpSerial_WiBro0			0x072E
#define	Aid_AmpSwVer_WiBro0				0x072F
#define	Aid_C_MWAmpSerial				0x0730
#define	Aid_RvsAmpOnOff_3G				0x0733
#define	Aid_RvsAmpOnOff_2G				0x0735
#define	Aid_FwdAmpOvrPwrFail_Wibro1		0x0737
#define	Aid_FwdAmpHighTempFail_Wibro1	0x0738
#define	Aid_FwdAmpVSWRFail_Wibro1		0x0739
#define	Aid_FwdAmpOnOff_Wibro1			0x073B
#define	Aid_AmpManufacture_WiBro1		0x073C
#define	Aid_AmpCapability_WiBro1		0x073D
#define	Aid_AmpOffCase_WiBro1			0x073E
#define	Aid_FwdAmpDeviceFail_Wibro1		0x0740
#define	Aid_WIBRO1_Amp_Reset			0x0741
#define	Aid_FwdAmpLinkFail_Wibro1		0x0742
#define	Aid_FwdAmpDCFail_Wibro1			0x0743
#define	Aid_AmpSerial_WiBro1			0x0744
#define	Aid_Wibro1_SW_Ver				0x0746
#define	Aid_Wibro_Path_Gap				0x0748
#define	Aid_Wibro_Path_Gap_Level		0x0749
#define	Aid_AmpOnOff_Lte0				0x0752
#define	Aid_AmpManufacture_Lte0			0x0753
#define	Aid_AmpCapability_Lte0			0x0754
#define	Aid_AmpOffCase_Lte0				0x0755
#define	Aid_Amp_Reset_Lte0				0x0757
#define	Aid_AmpSerial_Lte0				0x075A
#define	Aid_FwdAmpOvrPwrFail_Lte18_S	0x0761
#define	Aid_FwdAmpHighTempFail_Lte18_S	0x0762
#define	Aid_FwdAmpVSWRFail_Lte18_S		0x0763
#define Aid_FwdAmpOnOff_Lte18_S			0x0765
#define	Aid_FwdAmpManufacture_Lte18_S		0x0766
#define	Aid_FwdAmpCapability_Lte18_S		0x0767
#define	Aid_FwdAmpOffCase_Lte18_S			0x0768
#define	Aid_FwdAmpDeviceFail_Lte18_S	0x076A
#define Aid_FwdAmpReset_Lte18_S			0x076B
#define	Aid_FwdAmpLinkFail_Lte18_S		0x076C
#define	Aid_FwdAmpDCFail_Lte18_S		0x076D
#define	Aid_FwdAmpSerial_Lte18_S			0x076E
#define	Aid_FwdAmpSwVer_Lte18_S			0x076F
#define	Aid_FwdAmpOnOff_2G_Lte08_S			0x0774
#define	Aid_FwdAmpManufacture_2G_Lte08_S		0x0775
#define	Aid_FwdAmpCapability_2G_Lte08_S		0x0776
#define	Aid_FwdAmpOffCase_2G_Lte08_S			0x0777
#define Aid_FwdAmpReset_2G_Lte08_S				0x077A
#define	Aid_FwdAmpSerial_2G_Lte08_S			0x077D
#define	Aid_FwdAmpSwVer_2G_Lte08_S				0x077E
#define Aid_FwdAmpDeviceFail_2G_Lte08_S		0x0779
#define Aid_FwdAmpDCFail_2G_Lte08_S			0x077C
#define Aid_FwdAmpLinkFail_2G_Lte08_S		0x077B
#define Aid_FwdAmpOnOff_2G_Lte08_S			0x0774	
#define Aid_FwdAmpVSWRFail_2G_Lte08_S		0x0772
#define Aid_FwdAmpHighTempFail_2G_Lte08_S	0x0771
#define Aid_FwdAmpOvrPwrFail_2G_Lte08_S		0x0770

#define Aid_AmpInsert					0x0780	//2025 pncr 25-12-03

#define	Aid_AutoSDOnOff					0x0803
#define	Aid_TDDMode						0x0808
#define	Aid_TsRefMode					0x0809
#define Aid_FA_Aloc_Mode_3G				0x080C
#define Aid_FA_Aloc_Mode_2G				0x080F
#define Aid_FA_Aloc_Mode_WI0			0x0812
#define Aid_FA_Aloc_Mode_WI1			0x0813
#define Aid_FA_Aloc_Mode_LT0			0x081C
#define Aid_FA_Aloc_Mode_LT1			0x081D
#define	Aid_GreenModeUse				0x081C
#define	Aid_GreenModeOnOff				0x081D
#define	Aid_GreenModeStartTime			0x081E
#define	Aid_GreenModeStopTime			0x081F
#define	Aid_DigitalSleepModeOnOff		0x0820
#define	Aid_FA_Aloc_Mode_Ext3G			0x0821
#define	Aid_SectorSchedulingMode			0x0822
#define	Aid_SectorSchTime				0x0823
#define	Aid_SectorSchDate				0x0824
#define	Aid_SectorSchLte					0x0825
#define	Aid_SectorSchLteA				0x0826
#define	Aid_SectorSchRoLte				0x0827
#define	Aid_SectorSchRoLteA				0x0828
#define	Aid_MimoStandbyModeOnOff		0x0829
#define Aid_Lte08FwdPathSel				0x082C		
#define Aid_Lte18FwdPathSel				0x082D	
#define Aid_AmpStandbyModeOnOff			0x082E
#define Aid_AmpStandbyModeStartTime		0x082F
#define Aid_AmpStandbyModeEndTime		0x0830
#define Aid_AmpStandbyModePath			0x0831

#define Aid_Lte21FwdPathSel				0x0834
#define Aid_Lte26FwdPathSel				0x0835

#define Aid_SectorSchRoLte21			0x083A
#define Aid_SectorSchRoLte4th			0x083B

#define Aid_WcdmaRvsPathSel				0x083C

#define Aid_AmpStandbyModeSts			0x0844	
#if 1 //2019-05-26 AMP,Mimo Standby mode
#define	Aid_AmpStandbyModeEmergencyClearOnOff	 0x0845
#define	Aid_AmpStandbyModeEmergencyClearLvl		 0x0846
#define	Aid_MimoStandbyModeEnterLvl				 0x0847
#define	Aid_MimoStandbyModeClearLvl				 0x0848
#define	Aid_MimoStandbyModeStartTime			 0x0849
#define	Aid_MimoStandbyModeEndTime				 0x084A
#define	Aid_MimoStandbyModeStsMain				 0x084B
#endif /* NEVER */

#if 1	//2020-04-16 20pncr
#define	Aid_AsmMultiSch						 0x084D
#define	Aid_MimoStandbyEnterContinueTime	 0x084E
#define	Aid_MimoStandbyExitContinueTime		 0x084F
#define	Aid_CellSleepModeOnOff				 0x0850
#endif /* NEVER */

#if 1  //2021-09-24
#define	Aid_AmpOffContinueCnt_Msm			0x0851	//Mimo Standby Mode
#define	Aid_AmpOffContinueCnt_Asm			0x0852	//Amp Standby Mode
#define	Aid_AmpOffContinueCnt_Csm			0x0853	//Cell Sleep Mode
#endif /* NEVER */


#define	Aid_LinkFail					0x0900
#define	Aid_W_LNA0_Fail					0x0901
#define	Aid_W_LNA1_Fail					0x0902
#define	Aid_CWOnOff_3G_S					0x0903
#define	Aid_Rx0AutoGainSet				0x0905
#define	Aid_Rx1AutoGainSet				0x0906
#define	Aid_Rx0GainResult				0x0907
#define	Aid_Rx1GainResult				0x0908
#define	Aid_AgcOnOff_3G					0x090A	
#define	Aid_CW0Lvl_3G					0x0911
#define	Aid_CW1Lvl_3G					0x0912
#define	Aid_RcuReset					0x0914
#define	Aid_HostStn						0x0920
#define	Aid_FANo_3G						0x0921
#define	Aid_AutoReportPriod				0x0922
#define	Aid_AutoReportTime				0x0923
#define Aid_FANo_2G						0x0928
#define Aid_DigtalBD0Fail				0x0929
#define Aid_DigtalBD1Fail				0x092A
#define Aid_DigtalBD2Fail				0x092B
#define	Aid_ReportHours					0x092E
#define	Aid_C_LNA0_Fail					0x0930
#define	Aid_C_LNA1_Fail					0x0931
#define	Aid_CWOnOff_2G_S				0x0932
#define	Aid_CW1OnOff_2G					0x0933
#define	Aid_C_Rx0AutoGainSet			0x0934
#define	Aid_AgcOnOff_2G					0x0935
#define	Aid_C_Rx1AutoGainSet			0x0936
#define	Aid_CDMA_Rvs0AutoGainResult		0x0937
#define	Aid_CDMA_Rvs1AutoGainResult		0x0938
#define	Aid_CW0Lvl_2G					0x0939
#define	Aid_CW1Lvl_2G					0x093A
#define	Aid_PassLoss					0x093C
#define	Aid_CW0OnOff_WiBro0				0x0942
#define	Aid_CW1OnOff_WiBro1				0x0943
#define Aid_WIBRO_Rvs0AutoGainResult	0x0947
#define Aid_WIBRO_Rvs1AutoGainResult	0x0948
#define Aid_WIBRO_CW0Lvl				0x0949
#define Aid_WIBRO_CW1Lvl				0x094A
#define	Aid_FA							0x094C
#define Aid_WIBRO_FANo					0x0951
#define Aid_RFPassLossOnoff_3G 			0x0956
#define Aid_RFPathLossResult_3G			0x0957
#define Aid_WIBRO1_FANo					0x0958
#define	Aid_WCDMA_ResetCase				0x0959
#define	Aid_CDMA_ResetCase				0x095A
#define Aid_CDMA_RF_RESULT				0x095C
#define Aid_FA_2G						0x095D
#define	Aid_W_Amp_Moule_Use				0x0963
#define	Aid_W_Amp_Moule_Gain			0x0964
#define Aid_BandSelect_3G				0x0966
#define Aid_FA_3G						0x096E
#define Aid_FA_2G_MPR					0x096F
#define Aid_PathLoss_Result_3G			0x0957
#define Aid_PathLoss_Result_2G			0x095C

#define	Aid_SMS_TxRetry					0x0c00	
#define	Aid_ActChannel					0x0c01
#define	Aid_OneFAStatus					0x0c02
#define	Aid_RxMaxVal					0x0c03
#define	Aid_RxMinVal					0x0c04
#define	Aid_TxMaxVal					0x0c05
#define	Aid_TxMinVal					0x0c06
#define	Aid_AdjMaxVal					0x0c07
#define	Aid_AdjMinVal					0x0c08
#define	Aid_EcIo						0x0c09
#define	Aid_FARxValue					0x0c0a
#define	Aid_FAAdjValue					0x0c0b
#define	Aid_FAFerValue					0x0c0c
#define	Aid_PN_Val						0x0c0d
#define	Aid_EcIo_Val					0x0c0e
#define	Aid_Tx_Time						0x0c0f
#define	Aid_Master_PN					0x0c10
#define	Aid_AR_Mode						0x0c11
#define	Aid_Radio_ReportTime			0x0c12
#define	Aid_Radio_ReportPeriod			0x0c13
#define	Aid_TestStn						0x0c14
#define	Aid_Boot_Alarm					0x0c15
#define	Aid_PN_Update					0x0c16

#define	Aid_MW_Pll_Alarm				0x0D03
#define Aid_MW_Ch_Val					0x0D06
#define Aid_MW_OutPwr					0x0D08
#define Aid_MW_PLLLock					0x0D09
#define Aid_Freq_Stable					0x0D0A
#define Aid_MW_Manufacture				0x0D0B
#define Aid_MW_Serial					0x0D0C
#define Aid_MW_InPwr					0x0D0D
#define Aid_MWOnOff						0x0D0E
#define Aid_MWOffCase					0x0D0F
#define Aid_MW_Temp						0x0D1D
#define	Aid_TS_Offset					0x0D10
#define	Aid_TddGuardOffset				0x0D11
#define	Aid_TddRtg						0x0D12
#define	Aid_TddTtg						0x0D13
#define	Aid_TsRecvSts					0x0D14
#define	Aid_TsRmtRfDetSts				0x0D15
#define Aid_OptDistanceDelay			0x0D16
#define Aid_DelaySet_WiBro0				0x0D17
#define	Aid_DL_SW_FAIL_WiBro0			0x0D18
#define	Aid_LNA0_UL_SW_FAIL_WiBro0		0x0D19
#define	Aid_LNA0_UL_SW_FAIL_WiBro1		0x0D1A
#define	Aid_TSRmtRfDetSts_WiBro1		0x0D1E
#define	Aid_DL_SW_FAIL_WiBro1			0x0D1F
#define	Aid_Tx1DelayOffset				0x0D20
#define	Aid__10M_PLL_FAIL				0x0D21
#define	Aid_MW_TempHighLmt				0x0D21
#define	Aid_TDD_Rx1_DelayOffset			0x0D21
#define	Aid_Band_Select					0x0D22
#define	Aid_Band_Freq					0x0D23
#define	Aid_DelaySet_3G					0x0D24
#define	Aid_DelaySet_2G					0x0D25
#define Aid_Br1_Delay					0x0D2D
#define Aid_WI_OEM_Delay				0x0D2E
#define Aid_DelayMeasuredValue_3G		0x0D2F
#define Aid_DelayMeasuredValue_2G		0x0D30
#define Aid_DelayMeasuredValue_Wibro0	0x0D31
#define Aid_DelaySet_Lte08				0x0D43
#define Aid_DelayMeasuredValue_Lte08		0x0D44
#define Aid_T_OEM_Delay					0x0D45
//[A] 2013-10-17 BKN
//bkn - add Aid 131015
#define Aid_DelayMeasuredValue_Pos			0x0D48

#define Aid_FwdSystemDelay_LTE			0x0D4D
#define Aid_RvsMainSystemDelay_LTE			0x0D4E
#define Aid_RvsDivSystemDelay_LTE			0x0D4F

#define Aid_FwdSystemDelay_3G			0x0D51	
#define Aid_RvsMainSystemDelay_3G			0x0D52
#define Aid_RvsDivSystemDelay_3G			0x0D53

#define Aid_FwdSystemDelay_Wibro0		0x0D54	
#define Aid_RvsMainSystemDelay_Wibro0		0x0D55

#define Aid_FwdSystemDelay_Wibro1		0x0D56
#define Aid_RvsMainSystemDelay_Wibro1		0x0D57

#define Aid_FwdFPGADelay_LTE				0x0D58
#define Aid_RvsMainFPGADelay_LTE			0x0D59
#define Aid_RvsDivFPGADelay_LTE			0x0D5A

#define Aid_FwdFPGADelay_3G				0x0D5B
#define Aid_RvsMainFPGADelay_3G			0x0D5C
#define Aid_RvsDivFPGADelay_3G			0x0D5D

#define Aid_FwdFPGADelay_Wibro0			0x0D5E
#define Aid_RvsMainFPGADelay_Wibro0		0x0D5F

#define Aid_FwdFPGADelay_Wibro1			0x0D60
#define Aid_RvsMainFPGADelay_Wibro1		0x0D61
// end bkn
//[E]
#define Aid_BandSelect_2G				0x1002
#define Aid_IDSet						0x1003
#define Aid_UnitSts						0x1004
#define Aid_Shu_RoInstall				0x1005
#define Aid_RAU_Install						0x1006	//bkn -add  Aid 131015
#define Aid_CFROnOff_2G_DDR				0x1007
#define Aid_CFROnOff_3G					0x1008
#define Aid_CFROnOff_WiBro0				0x1009
#define Aid_CFROnOff_WiBro1				0x100A
#define Aid_CFRValue_2G					0x100B
#define Aid_CFRValue_3G					0x100C
#define Aid_CFRValue_WiBro0				0x100D
#define Aid_CFRValue_WiBro1				0x100E
#define Aid_FA_WiBro0					0x1013
#define Aid_FA_WiBro1					0x1014
#define	Aid_CMHURCUReset				0x1015
#define Aid_ALCFixOnOff					0x1017
#define Aid_DpdMdlAlm_3G				0x1019
#define Aid_DpdMdlAlm_2G				0x101A
#define Aid_ALCATT_3G					0x101D
#define Aid_ALCATT_2G					0x101E
#define Aid_ALCATT_WI0					0x101F
#define Aid_ALCATT_WI1					0x1020
#define Aid_DpdMdlAlm_Wibro0			0x1025
#define Aid_DpdMdlAlm_Wibro1			0x1026
#define Aid_FA_FilterOnOff_3G			0x102B
#define Aid_DpdMdlAlmReason_3G			0x102D
#define Aid_DpdMdlAlmReason_2G			0x102E
#define Aid_DpdMdlAlmReason_WiBro0		0x102F
#define Aid_DpdMdlAlmReason_WiBro1		0x1030
#define Aid_PwrSupplyLow				0x1039
#define Aid_BandSelect_LT				0x1041
#define Aid_BandSelect_Lte08			0x1042
#define Aid_CWOnOff_LT0					0x1046
#define Aid_CWOnOff_LT1					0x1047
#define Aid_CFROnOff_LT0				0x1048
#define Aid_CFROnOff_LT1				0x1049
#define Aid_InAlcAtt_Lte1				0x104A
//#define Aid_CWSelect_Lte				0x104B
#define Aid_CFRValue_LT0				0x104B
#define Aid_CFRValue_LT1				0x104C
#define Aid_CFRValue_Lte1				0x1077
#define Aid_CFRValue_Lte0A				0x107A
#define Aid_CFRValue_Lte1A				0x107B

#define Aid_ExtPD2Pwr					0x1100
#define Aid_LDWaveInfo					0x1110
#define Aid_SfpInsertMain				0x1111
#define Aid_SFPInsertInfo0				0x1112
#define Aid_SFPInsertInfo1				0x1113
#define Aid_PD4PwrLowerLmt				0x1116
#define Aid_PD5PwrLowerLmt				0x1117
#define Aid_ExtPD1PwrLowerLmt			0x1118
#define Aid_ExtPD2PwrLowerLmt			0x1119
#define Aid_LD4Fail_1st					0x1129
#define Aid_LD5Fail_1st					0x112A
#define Aid_LD6Fail_1st					0x112B
#define Aid_PD6Fail_1st					0x112C
#define Aid_PD6Pwr						0x112D
#define Aid_PD6PwrLowerLmt				0x112E
#define Aid_LD7Fail_1st					0x112F
#define Aid_PD7Fail_1st					0x1130
#define Aid_PD7Pwr						0x1131
#define Aid_PD7PwrLowerLmt				0x1132
#define	Aid_LD8Fail_1st					0x1133
#define	Aid_PD8Fail_1st					0x1134
#define	Aid_PD8Pwr						0x1135
#define	Aid_PD8PwrLowerLmt				0x1136
#define Aid_SfpInsertExt0				0x113C
#define Aid_SfpLdWaveLengthInfo			0x113E
#define Aid_InstallInformation 			0x113D
#define Aid_Bip0Alarm					0x113F
#define Aid_ExtBip0Alarm				0x1148
#define Aid_ExtBip1Alarm				0x1149
#define Aid_BipAlarmCnt					0x114A
#define Aid_BipSumTime					0x114B
#define Aid_EBER						0x114C
#define Aid_SfpInsertExt1				0x114D//#define Aid_LD9Fail_1st					0x114D

#define Aid_PD9Fail_1st					0x114E
#define	Aid_PD9Pwr						0x114F
#define	Aid_PD9PwrLowerLmt				0x1150
#define	Aid_LD0Fail_2nd					0x1151
#define	Aid_PD0Fail_2nd					0x1152
#define	Aid_PD0Pwr_2nd					0x1153
#define	Aid_PD0PwrLowerLmt_2nd			0x1154
#define	Aid_LD1Fail_2nd					0x1155
#define	Aid_PD1Fail_2nd					0x1156
#define	Aid_PD1Pwr_2nd					0x1157
#define	Aid_PD1PwrLowerLmt_2nd			0x1158
#define	Aid_LD2Fail_2nd					0x1159
#define	Aid_PD2Fail_2nd					0x115A
#define	Aid_PD2Pwr_2nd					0x115B
#define	Aid_PD2PwrLowerLmt_2nd			0x115C
#define	Aid_LD3Fail_2nd					0x115D
#define	Aid_PD3Fail_2nd					0x115E
#define	Aid_PD3Pwr_2nd					0x115F



#define	Aid_SfpBitRateBr0				0x1160
#define	Aid_SfpBitRateExt0				0x1169
#define	Aid_SfpBitRateExt1				0x116A

#define Aid_SpfTempBr0					0x116D
#define Aid_SpfTempExt0					0x1176
#define Aid_SpfTempExt1					0x1177

#define	Aid_PD3PwrLowerLmt_2nd			0x1160
#define	Aid_LD4Fail_2nd					0x1161
#define	Aid_PD4Fail_2nd					0x1162
#define	Aid_PD4Pwr_2nd					0x1163
#define	Aid_PD4PwrLowerLmt_2nd			0x1164
#define	Aid_LD5Fail_2nd					0x1165
#define	Aid_PD5Fail_2nd					0x1166
#define	Aid_PD5Pwr_2nd					0x1167
#define	Aid_PD5PwrLowerLmt_2nd			0x1168
#define	Aid_LD6Fail_2nd					0x1169
#define	Aid_PD6Fail_2nd					0x116A
#define	Aid_PD6Pwr_2nd					0x116B
#define	Aid_PD6PwrLowerLmt_2nd			0x116C
#define	Aid_LD7Fail_2nd					0x116D
#define	Aid_PD7Fail_2nd					0x116E
#define	Aid_PD7Pwr_2nd					0x116F
#define	Aid_PD7PwrLowerLmt_2nd			0x1170
#define	Aid_PD8Pwr_2nd					0x1173
#define	Aid_PD8PwrLowerLmt_2nd			0x1174
#define	Aid_PD9Pwr_2nd					0x1177
#define	Aid_PD9PwrLowerLmt_2nd			0x1178

#define Aid_Systemdatetime				0x1911

#define	Aid_FwdPwr_Lte08_M				0x1B00
#define	Aid_FwdOutUpperLmt_Lte08_M		0x1B01
#define	Aid_FwdOutLowerLmt_Lte08_M		0x1B02
//2013-11-11	#define	Aid_FwdPwr_Lte1A1				0x1B06 
//2013-11-11	#define	Aid_FwdPwr_Lte0A2				0x1B15
//2013-11-11	#define	Aid_FwdPwr_Lte1A2				0x1B1E
#define	Aid_FwdOutAttn_Lte08_M			0x1B2A
//#define	Aid_FwdOutAttn_Lte0A			0x1B3B 
#define	Aid_FwdOutLowerLmt_2G_Lte08_S		0x1B3C
#define	Aid_FwdPwr_Lte18_M 				0x1B45
#define Aid_FwdOutUpperLmt_Lte18_M		0x1B46
#define Aid_FwdOutLowerLmt_Lte18_M		0x1B47
#define	Aid_FwdPwr_Ext3G				0x1B48 
#define	Aid_FwdOutUpperLmt_Ext3G		0x1B49 
#define	Aid_FwdOutLowerLmt_Ext3G		0x1B4A 
#define	Aid_FwdOutAttn_Ext3G			0x1B4B
#define	Aid_FwdOutAttn_Lte18_M			0x1B6F 
//2013-11-11	#define	Aid_FwdPwr_Lte0A1				0x1B70

#define Aid_RvsGainBalance_Lte08_M 		0x1C02
#define Aid_RvsGain_Lte08_M				0x1C03
#define Aid_Rvs1GainBalance_Lte1A1 		0x1C07
//2013-11-11	#define Aid_RvsGain_Lte1A1		 		0x1C08
#define Aid_Rvs0GainBalance_Lte0A2 		0x1C0C
#define Aid_RvsGain_Lte0A2		 		0x1C0D
#define Aid_Rvs1GainBalance_Lte1A2 		0x1C13
#define Aid_RvsGain_Lte1A2 				0x1C14
#define Aid_Rvs1OutPwr_Lte08 			0x1C52
#define	Aid_RvsOverIn_Lte08_M			0x1C21
//2013-11-11	#define Aid_Rvs0OutPwr_Lte0A1 			0x1C22
#define	Aid_RvsOverIn_Lte0A1			0x1C24
#define	Aid_RvsOverIn_Lte0A2			0x1C27
//2013-11-11	#define Aid_Rvs0OutPwr_Lte0A2 			0x1C25
#define	Aid_RvsOverIn_Lte1A1			0x1C2A
#define	Aid_RvsOverIn_Lte1A2			0x1C2D
#define	Aid_RvsGainBalance_2G_Lte08_S	0x1C2E
#define	Aid_Rvs0OutPwr_Ext3G			0x1C32
#define	Aid_Rvs1OutPwr_Ext3G			0x1C35
#define	Aid_Rvs0OutPwr_Sector2Lte0			0x1C38
#define	Aid_Rvs1OutPwr_Sector2Lte1			0x1C3B
#define	Aid_Rvs0OutPwr_ExtLte0			0x1C38
#define	Aid_Rvs1OutPwr_ExtLte1			0x1C3B
#define	Aid_Rvs0OutPwr_ExtLte0A1		0x1C3E
#define	Aid_Rvs0OutPwr_ExtLte1A1		0x1C41
#define	Aid_Rvs0OutPwr_ExtLte0A2		0x1C44
#define	Aid_Rvs0OutPwr_ExtLte1A2		0x1C47
#define	Aid_RvsPathSel_3G				0x1C4C
#define Aid_Rvs0Attn_Ext3G				0x1C34
#define Aid_Rvs1Attn_Ext3G				0x1C37
#define Aid_Rvs0Attn_LteSec2			0x1C3A
#define Aid_Rvs1Attn_LteSec2			0x1C3D
//2013-11-11	#define 	Aid_Rvs0Attn_LteA1Sec2			0x1C40
//2013-11-11	#define 	Aid_Rvs1Attn_LteA1Sec2			0x1C43
#define Aid_Rvs0Attn_LteA2Sec2			0x1C46
#define Aid_Rvs1Attn_LteA2Sec2			0x1C49

//2013-11-11	#define 	Aid_Rvs0Attn_LteSec3				0x1C63
//2013-11-11	#define 	Aid_Rvs1Attn_LteSec3				0x1C66
//2013-11-11	#define 	Aid_Rvs0Attn_LteA1Sec3			0x1C69
//2013-11-11	#define 	Aid_Rvs1Attn_LteA1Sec3			0x1C6C
//2013-11-11	#define	Aid_Rvs0Attn_LteA2				0x1C0F
//2013-11-11	#define	Aid_Rvs1Attn_LteA2				0x1C51
//2013-11-11	#define	Aid_Rvs0Attn_LteA1				0x1C4F
//2013-11-11	#define	Aid_Rvs1Attn_LteA1				0x1C50
//#define	Aid_RvsOverIn_Ext3G				0x1C4B
#define	Aid_RvsGainBalanceOnOff			0x1C4B
#define	Aid_Rvs0GainBalance_Lte0A1		0x1C4D
#define	Aid_Rvs0GainBalance_Ext3G		0x1C4E
//#define	Aid_RvsGain_2G_Lte0				0x1C5E
//2013-11-11	#define	Aid_RvsGain_Lte0A1				0x1C5F
#define	Aid_RvsGain_WiBro0				0x1C60

#define	Aid_RvsGain_Lte18_M				0x1C6D
#define	Aid_Rvs0OutPwr_Lte18			0x1C6E
#define	Aid_Rvs1OutPwr_Lte18			0x1C70
#define	Aid_Rvs0OutPwr_Sector2Lte0A		0x1C72
#define	Aid_Rvs1OutPwr_Sector2Lte1A		0x1C75
#define	Aid_Rvs0Attn_LteASec2			0x1C74
#define	Aid_Rvs1Attn_LteASec2			0x1C77
#define	Aid_RvsAttn						0x1C7A
#define	Aid_RvsOffsetAttn				0x1C7B
#define	Aid_CWOnOff_Lte08_S				0x1D02
//2013-11-11	#define	Aid_CW0OnOff_Lte0A1				0x1D03
//2013-11-11	#define	Aid_CW0OnOff_Lte0A2				0x1D04
#define	Aid_CWOnOff_Lte08_M				0x1D05
//2013-11-11	#define	Aid_CW1OnOff_Lte1A1				0x1D06
//2013-11-11	#define	Aid_CW1OnOff_Lte1A2				0x1D07
//2013-11-11	#define	Aid_CW0OnOff_Ext3G				0x1D08	
#define	Aid_CWFreq_3G_S				 	0x1D09

#define	Aid_CWFreq_2G_S					0x1D0A
#define	Aid_CW0Freq_WiBro0				0x1D0B
#define	Aid_CWFreq_Lte08_S				0x1D0C	
//2013-11-11	#define	Aid_CW0Freq_Lte0A1				0x1D0D			
//2013-11-11	#define	Aid_CW0Freq_Lte0A2				0x1D0E	
#define	Aid_CW0Freq_Ext3G 				0x1D12
#define	Aid_CWFreq_Lte08_M				0x1D0F	
//2013-11-11	#define	Aid_CW1Freq_Lte1A1				0x1D10	
//2013-11-11	#define	Aid_CW1Freq_Lte1A2				0x1D11
#define	Aid_CFRValue_2G_Lte0			0x1D15
#define	Aid_DpdMdlAlm_2G_Lte08_S		0x1D17
#define	Aid_DpdMdlAlm_Lte08_M			0x1D18
#define	Aid_DpdMdlAlm_Lte18_S			0x1D19
#define	Aid_DpdMdlAlm_Lte18_M			0x1D1A
#define	Aid_DpdMdlAlmReason_2G_Lte08_S	0x1D1C
#define	Aid_DpdMdlAlmReason_Lte08_M		0x1D1D
#define	Aid_DpdMdlAlmReason_Lte18_S		0x1D1E
#define	Aid_DpdMdlAlmReason_Lte18_M		0x1D1F
#define	Aid_DpdMdlAlmReason_Ext3G		0x1D20	
//2013-11-11	#define	Aid_PimMeasureCtrl_Main			0x1D21
//2013-11-11	#define	Aid_PimMeasureVal_Main			0x1D22
//2013-11-11	#define	Aid_PimMeasureUpperLmt			0x1D23
//2013-11-11	#define	Aid_SecondHamonicMeasureCtrl_Main	0x1D24
//2013-11-11	#define	Aid_SecondHamonicMeasureVal_Main		0x1D25
//2013-11-11	#define	Aid_SecondHamonicUpperLmt		0x1D26
#define	Aid_FA_Ext3G					0x1D28
#define Aid_BandSelect_Lte18			0x1D29
#define Aid_TimeTick 					0x1D30
#define Aid_DigtalBD0LinkFail			0x1D3B
#define Aid_BandSelect_Wibro			0x1D43
//2013-11-11	#define	Aid_PimMeasureCtrl_Mimo				0x1D46
//2013-11-11	#define	Aid_PimMeasureVal_Mimo				0x1D47
//2013-11-11	#define	Aid_SecondHamonicMeasureCtrl_Mimo	0x1D48
//2013-11-11	#define	Aid_SecondHamonicMeasureVal_Mimo	0x1D49
//2013-11-11	#define	Aid_PimHamonicMeasureTime			0x1D4A
//2013-11-11	#define	Aid_PimHamonicMeasurePeriod			0x1D4B
#define	Aid_FA_3G_Sector2				0x1D4C
#define	Aid_FA_3G_Sector3				0x1D4D
#define	Aid_FA_2G_Sector2				0x1D4E
#define	Aid_FA_WiBro0_Sector2			0x1D4F
#define	Aid_FA_WiBro1_Sector2			0x1D50

#define	Aid_CW0Freq_3G_Sector2			0x1D51
#define	Aid_CW0Freq_3G_Sector3			0x1D52
#define	Aid_CW0Freq_2G_Sector2			0x1D53
#define	Aid_CW0Freq_WiBro0_Sector2		0x1D54			
#define Aid_CW0OnOff_3G_Sector2			0x1D55		
#define Aid_CW1OnOff_3G_Sector2			0x1D56		
#define Aid_CW0OnOff_3G_Sector3			0x1D57		
#define Aid_CW1OnOff_3G_Sector3			0x1D58		
#define Aid_CW0OnOff_2G_Sector2			0x1D59		
#define Aid_CW1OnOff_2G_Sector2			0x1D5A		
#define Aid_CW0OnOff_WiBro0_Sector2		0x1D5B		
#define Aid_CW1OnOff_WiBro1_Sector2		0x1D5C		
#define Aid_DpdMdlOnOff_3G_Sector2		0x1D5D		
#define Aid_DpdMdlOnOff_3G_Sector3		0x1D5E		
#define Aid_DpdMdlOnOff_2G_Sector2		0x1D5F		
#define Aid_DpdMdlOnOff_WiBro0_Sector2	0x1D60		
#define Aid_DpdMdlOnOff_WiBro1_Sector2	0x1D61		
//#define Aid_DpdMdlAlmReason_3G_Sector2		0x1D62		
//#define Aid_DpdMdlAlmReason_3G_Sector3		0x1D63		
//#define Aid_DpdMdlAlmReason_2G_Sector2		0x1D64		
//#define Aid_DpdMdlAlmReason_WiBro0_Sector2	0x1D65	
//#define Aid_DpdMdlAlmReason_WiBro1_Sector2	0x1D66	
#define Aid_DigtalBD3Fail					0x1D67	
#define Aid_DigtalBD4Fail					0x1D68

#define Aid_BandSelect_Lte21			0x1D6F
#define Aid_BandSelect_Lte26			0x1D70

#define Aid_DpdMdlAlm_Lte4th_M			0x1D74 
#define Aid_DpdMdlAlm_Lte4th_S			0x1D73 

#define Aid_DpdMdlAlm_WLte21_M			0x1D72 
#define Aid_DpdMdlAlm_WLte21_S			0x1D71 

#define Aid_DpdMdlAlm_Lte26_S			0x1D73
#define Aid_DpdMdlAlm_Lte26_M			0x1D74

#define Aid_DpdMdlAlmReason_WLte21_S	0x1D75
#define Aid_DpdMdlAlmReason_WLte21_M	0x1D76
#define Aid_DpdMdlAlmReason_Lte26_S		0x1D77
#define Aid_DpdMdlAlmReason_Lte26_M		0x1D78




#define Aid_CdmaUse_Sector2				0x1E00	
#define Aid_WcdmaUse_Sector2			0x1E01	
#define Aid_WiBro0Use_Sector2			0x1E02
#define Aid_WcdmaUse_Sector3			0x1E08	
#define	Aid_Lte18SisoUse				0x1E0E
#define	Aid_Lte18MimoUse				0x1E0F

#define	Aid_Lte21SisoUse 				0x1E10
#define	Aid_Lte21MimoUse 				0x1E11
#define	Aid_Lte26SisoUse				0x1E12
#define	Aid_Lte26MimoUse				0x1E13
#define	Aid_AddOnSectorModeUse			0x1E14

#define	Aid_AddOnBtsUse					0x1E16
#define	Aid_BatteryFail					0x1E1A
#define	Aid_AddOnRptType				0x1E1C

#define	Aid_OSMCtrl						0x1E1D

#define	Aid_SeverIP						0x1E20

#define	Aid_ExtFAN_Auto					0x1E21			//2015-07-13		
#define	Aid_ExtFANOnOff					0x1E22			//2015-07-13	
#define	Aid_ExtFANOnAction				0x1E23			//2015-07-13
#define	Aid_ExtFANOffAction				0x1E24			//2015-07-13


#define Aid_Pci_Lte08					0x1E41
#define Aid_Pci_Lte18					0x1E42
#define Aid_Pci_Lte21					0x1E43
#define Aid_Psc_3G						0x1E44

#define Aid_Pci_Lte800_Sec2				0x1E4B
#define Aid_Pci_Lte1_8_Sec2				0x1E4C
#define Aid_Pci_Lte2_1_Sec2				0x1E4D
#define Aid_Pci_3G_Sec2					0x1E4E

#define Aid_Pci_Lte26_20M				0x1E54			//2016-05-24
#define Aid_Pci_Lte26_20M_Sec2			0x1E55			//2016-05-24
#define Aid_Pci_Lte26_10M				0x1E5B			//2016-05-24
#define Aid_Pci_Lte26_10M_Sec2			0x1E5C			//2016-05-24

#define	Aid_FAN2_Auto					0x1E5D
#define	Aid_FAN2OnOff					0x1E5E
#define	Aid_FAN2OnAction				0x1E5F
#define	Aid_FAN2OffAction				0x1E60
#define	Aid_PsuLinkFail					0x1E61
#define	Aid_DigtalBDLinkFail_M			0x1E62

#define Aid_DtuVolt						0x1E64			//2017-03-15 Dtu Volt
#define Aid_TypeMissmatch				0x1E65			//2017-04-24 TypeMissmatch	

#define Aid_ExtFanSisoAlm				0x1E76			//2017-06-21 Fan	
#define Aid_ExtFanMimoAlm				0x1E77			//2017-06-21 Fan	

#define Aid_PeriodFanOnOff				0x1E7D 		//2021-09-24


#define	Aid_FwdAmpOvrPwrFail_Lte08_M		0x1F00
#define	Aid_FwdAmpHighTempFail_Lte08_M		0x1F01
#define	Aid_FwdAmpVSWRFail_Lte08_M			0x1F02
#define	Aid_FwdAmpOnOff_Lte08_M				0x1F04
#define	Aid_FwdAmpManufacture_Lte08_M			0x1F05
#define	Aid_FwdAmpCapability_Lte08_M			0x1F06
#define	Aid_FwdAmpOffCase_Lte08_M				0x1F07
#define	Aid_FwdAmpReset_Lte08_M				0x1F0A
#define	Aid_FwdAmpDeviceFail_Lte08_M		0x1F09
#define	Aid_FwdAmpLinkFail_Lte08_M			0x1F0B
#define	Aid_FwdAmpDCFail_Lte08_M			0x1F0C
#define	Aid_FwdAmpSwVer_Lte08_M				0x1F0E
#define	Aid_FwdAmpSerial_Lte08_M				0x1F0D
#define	Aid_FwdAmpOvrPwrFail_Lte18_M		0x1F10
#define	Aid_FwdAmpHighTempFail_Lte18_M		0x1F11
#define	Aid_FwdAmpVSWRFail_Lte18_M			0x1F12
#define	Aid_FwdAmpOnOff_Lte18_M				0x1F14
#define	Aid_FwdAmpManufacture_Lte18_M			0x1F15
#define	Aid_FwdAmpCapability_Lte18_M			0x1F16
#define	Aid_FwdAmpOffCase_Lte18_M				0x1F17
#define	Aid_FwdAmpDeviceFail_Lte18_M		0x1F19
#define	Aid_FwdAmpReset_Lte18_M				0x1F1A
#define	Aid_FwdAmpLinkFail_Lte18_M			0x1F1B
#define	Aid_FwdAmpDCFail_Lte18_M			0x1F1C
#define	Aid_AmpSerial_Lte18_M				0x1F1D
#define	Aid_AmpSwVer_Lte18_M				0x1F1E
#define	Aid_AmpOnOff_Ext3G				0x1F24
#define	Aid_AmpManufacture_Ext3G		0x1F25
#define	Aid_AmpCapability_Ext3G			0x1F26
#define	Aid_AmpOffCase_Ext3G			0x1F27
#define	Aid_AmpSerial_Ext3G				0x1F2D
#define	Aid_AmpReset_Ext3G				0x1F2A
#define	Aid_ApdVersion_3G				0x1F2F
#define	Aid_ApdVersion_2G_Lte0			0x1F30
#define	Aid_ApdVersion_Lte1				0x1F31
#define	Aid_ApdVersion_Lte0A			0x1F32
#define	Aid_ApdVersion_Lte1A			0x1F33
#define Aid_ApdVersion_WiBro0			0x1F34		
//#define Aid_ApdVersion_2G 				0x1F35		
//#define Aid_ApdVersion_2G_Sector2 		0x1F36		
//#define Aid_ApdVersion_3G_Sector2 		0x1F37		
//#define Aid_ApdVersion_3G_Sector3 		0x1F38		
//#define Aid_ApdVersion_WiBro1 			0x1F39		
//#define Aid_ApdVersion_WiBro0_Sector2	0x1F3A		
//#define Aid_ApdVersion_WiBro1_Sector2  	0x1F3B	
#define Aid_FwdAmpOvrPwrFail_3G_Sector2  	0x1F3C	
#define Aid_FwdAmpHighTempFail_3G_Sector2 	0x1F3D	
#define Aid_FwdAmpVSWRFail_3G_Sector2 		0x1F3E	
//#define Aid_FwdAmpOnOff_3G_Sector2 			0x1F3F	
//#define Aid_AmpManufacture_3G_Sector2		0x1F40
#define Aid_AmpCapability_3G_Sector2 		0x1F41		 
#define Aid_AmpSerial_3G_Sector2			0x1F42		
#define Aid_AmpSwVer_3G_Sector2				0x1F43	

#define Aid_FwdAmpDeviceFail_WLte21_S		0x1F49 
#define Aid_FwdAmpDCFail_WLte21_S			0x1F4C 
#define Aid_FwdAmpLinkFail_WLte21_S			0x1F4B 
#define Aid_FwdAmpVSWRFail_WLte21_S			0x1F42 
#define Aid_FwdAmpHighTempFail_WLte21_S		0x1F41 
#define Aid_FwdAmpOvrPwrFail_WLte21_S		0x1F40 

#define Aid_FwdAmpOnOff_WLte21_S			0x1F44
#define Aid_FwdAmpManufacture_WLte21_S		0x1F45
#define Aid_FwdAmpCapability_WLte21_S		0x1F46	
#define Aid_FwdAmpOffCase_WLte21_S			0x1F47
#define Aid_FwdAmpSerial_WLte21_S			0x1F4D
#define Aid_FwdAmpSwVer_WLte21_S			0x1F4E
#define Aid_FwdAmpReset_WLte21_S			0x1F4A


#define Aid_FwdAmpDeviceFail_WLte21_M		0x1F59
#define Aid_FwdAmpDCFail_WLte21_M			0x1F5C
#define Aid_FwdAmpLinkFail_WLte21_M			0x1F5B

#define Aid_FwdAmpVSWRFail_WLte21_M			0x1F52
#define Aid_FwdAmpHighTempFail_WLte21_M		0x1F51
#define Aid_FwdAmpOvrPwrFail_WLte21_M		0x1F50

#define Aid_FwdAmpOnOff_WLte21_M			0x1F54
#define Aid_FwdAmpManufacture_WLte21_M		0x1F55
#define Aid_FwdAmpCapability_WLte21_M		0x1F56
#define Aid_FwdAmpOffCase_WLte21_M			0x1F57
#define Aid_FwdAmpSerial_WLte21_M			0x1F5D
#define Aid_FwdAmpSwVer_WLte21_M			0x1F5E
#define Aid_FwdAmpReset_WLte21_M			0x1F5A


#define Aid_FwdAmpDeviceFail_Lte26_S		0x1F69 
#define Aid_FwdAmpDCFail_Lte26_S			0x1F6C 
#define Aid_FwdAmpLinkFail_Lte26_S			0x1F6B 

#define Aid_FwdAmpVSWRFail_Lte26_S			0x1F62 
#define Aid_FwdAmpHighTempFail_Lte26_S		0x1F61 
#define Aid_FwdAmpOvrPwrFail_Lte26_S		0x1F60 

#define Aid_FwdAmpOnOff_Lte26_S				0x1F64
#define Aid_FwdAmpManufacture_Lte26_S		0x1F65
#define Aid_FwdAmpCapability_Lte26_S		0x1F66
#define Aid_FwdAmpOffCase_Lte26_S			0x1F67
#define Aid_FwdAmpSerial_Lte26_S			0x1F6D
#define Aid_FwdAmpSwVer_Lte26_S				0x1F6E
#define Aid_FwdAmpReset_Lte26_S				0x1F6A


#define Aid_FwdAmpDeviceFail_Lte26_M		0x1F79 
#define Aid_FwdAmpDCFail_Lte26_M			0x1F7C 
#define Aid_FwdAmpLinkFail_Lte26_M			0x1F7B 

#define Aid_FwdAmpOnOff_Lte26_M				0x1F74 
#define Aid_FwdAmpVSWRFail_Lte26_M			0x1F72 
#define Aid_FwdAmpHighTempFail_Lte26_M		0x1F71 
#define Aid_FwdAmpOvrPwrFail_Lte26_M		0x1F70 

#define Aid_FwdAmpOnOff_Lte26_M				0x1F74
#define Aid_FwdAmpManufacture_Lte26_M		0x1F75
#define Aid_FwdAmpCapability_Lte26_M		0x1F76
#define Aid_FwdAmpOffCase_Lte26_M			0x1F77
#define Aid_FwdAmpSerial_Lte26_M			0x1F7D
#define Aid_FwdAmpSwVer_Lte26_M				0x1F7E
#define Aid_FwdAmpReset_Lte26_M				0x1F7A


#define Aid_FwdAmpLinkFail_3G_Sector2		0x1F45
#define Aid_FwdAmpDCFail_3G_Sector2			0x1F46
#define Aid_AmpOffCase_3G_Sector2			0x1F47
#define Aid_FwdAmpDeviceFail_3G_Sector2		0x1F48
#define Aid_FwdAmpOvrPwrFail_3G_Sector3		0x1F49
#define Aid_FwdAmpHighTempFail_3G_Sector3	0x1F4A
#define Aid_FwdAmpVSWRFail_3G_Sector3		0x1F4B
//#define Aid_FwdAmpOnOff_3G_Sector3			0x1F4C
#define Aid_AmpManufacture_3G_Sector3		0x1F4D
#define Aid_AmpCapability_3G_Sector3 		0x1F4E		
#define Aid_AmpSerial_3G_Sector3			0x1F4F		
#define Aid_AmpSwVer_3G_Sector3				0x1F50		
#define Aid_FwdAmpLinkFail_3G_Sector3		0x1F52		
#define Aid_FwdAmpDCFail_3G_Sector3			0x1F53		
#define Aid_AmpOffCase_3G_Sector3			0x1F54
#define Aid_FwdAmpDeviceFail_3G_Sector3		0x1F55
#define Aid_FwdAmpOvrPwrFail_2G_Sector2		0x1F56
#define Aid_FwdAmpHighTempFail_2G_Sector2	0x1F57
#define Aid_FwdAmpVSWRFail_2G_Sector2		0x1F58
//#define Aid_FwdAmpOnOff_2G_Sector2			0x1F59
#define Aid_AmpManufacture_2G_Sector2		0x1F5A
#define Aid_AmpCapability_2G_Sector2 		0x1F5B		
#define Aid_AmpSerial_2G_Sector2			0x1F5C		
#define Aid_AmpSwVer_2G_Sector2				0x1F5D		
#define Aid_FwdAmpLinkFail_2G_Sector2		0x1F5F		
#define Aid_FwdAmpDCFail_2G_Sector2			0x1F60		
#define Aid_FwdAmpDeviceFail_2G_Sector2		0x1F62		
#define Aid_AmpOffCase_2G_Sector2			0x1F61
#define Aid_AmpManufacture_WiBro0_Sector2 	0x1F63
#define Aid_AmpCapability_WiBro0_Sector2	0x1F64	
#define Aid_AmpCapability_WiBro1_Sector2 	0x1F65	
#define Aid_AmpSerial_WiBro0_Sector2		0x1F66	
#define Aid_FwdAmpOvrPwrFail_Wibro0_Sector2	0x1F67	
#define Aid_FwdAmpOvrPwrFail_Wibro1_Sector2	0x1F68	
#define Aid_FwdAmpHighTempFail_Wibro0_Sector2	0x1F69	
#define Aid_FwdAmpHighTempFail_Wibro1_Sector2	0x1F6A	
#define Aid_FwdAmpVSWRFail_Wibro0_Sector2	0x1F6B	
#define Aid_FwdAmpVSWRFail_Wibro1_Sector2	0x1F6C	
#define Aid_FwdAmpDeviceFail_Wibro0_Sector2	0x1F6D	
#define Aid_FwdAmpDeviceFail_Wibro1_Sector2	0x1F6E	
#define Aid_AmpSwVer_WiBro0_Sector2			0x1F6F	
#define Aid_FwdAmpLinkFail_Wibro0_Sector2	0x1F72	
#define Aid_FwdAmpOnOff_Wibro0_Sector2		0x1F73	
#define Aid_FwdAmpOnOff_Wibro1_Sector2		0x1F74	
#define Aid_AmpOffCase_WiBro0_Sector2 		0x1F75
#define Aid_AmpOffCase_WiBro1_Sector2		0x1F76
#define Aid_FwdAmpDCFail_Wibro0_Sector2		0x1F77	
#define Aid_FwdAmpDCFail_Wibro1_Sector2		0x1F78	

//2013-11-11	#define	Aid_DelaySet_Lte0A1				0x2000
#define	Aid_DelayMeasuredValue_LteA		0x201D	//2013-11-11 Aid_DelayMeasuredValue_Lte0A1	0x2001
//2013-11-11	#define	Aid_DelaySet_Lte0A2				0x2002
#define	Aid_DelayMeasuredValue_Lte0A2			0x2003
#define	Aid_DelaySet_Ext3G						0x2004
#define	Aid_DelayMeasuredValue_Ext3G			0x2005
#define	Aid_DelayOffsetSet_Lte1					0x2006
//2013-11-11	#define	Aid_DelayOffsetSet_Lte1A1		0x2007
//2013-11-11	#define	Aid_DelayOffsetSet_Lte1A2		0x2008



#define Aid_DelaySet_Lte21						0x201F
#define Aid_DelaySet_Lte26						0x2020

#define Aid_DelayMeasuredValue_Lte21			0x2021
#define Aid_DelayMeasuredValue_Lte26			0x2022

#define Aid_DelayOffsetSet_Lte21 				0x2023
#define Aid_DelayOffsetSet_Lte26 				0x2024


#define Aid_RvsAmpFail_Lte18_S					0x2123
#define Aid_RvsAmpFail_Lte18_M					0x2137	

#define Aid_LocalFail_WLte21_M					0x2155	
#define Aid_DrvRvsAmpOnOff_WLte21_M				0x2159	
#define Aid_RvsAmpFail_WLte21_M					0x2153	
#define Aid_FwdAmpFail_WLte21_M					0x2149	
	
#define Aid_LocalFail_WLte21_S					0x2154	
#define Aid_DrvRvsAmpOnOff_WLte21_S				0x2158	
#define Aid_RvsAmpFail_WLte21_S					0x2152	
#define Aid_FwdAmpFail_WLte21_S					0x2148	
#define Aid_LocalFail_Lte4th_M					0x2157


#define Aid_RvsAmpFail_Lte26_20M_S				0x214E
#define Aid_RvsAmpFail_Lte26_20M_M				0x214F
#define Aid_FwdAmpFail_Lte4th_M					0x2145	

#define Aid_LocalFail_Lte26_20M_S				0x2156
#define Aid_LocalFail_Lte26_20M_M				0x2157


#define Aid_DrvRvsAmpOnOff_Lte26_20M_S			0x215A
#define Aid_DrvRvsAmpOnOff_Lte26_20M_M			0x215B
#define Aid_LocalFail_Lte18_S					0x215C


#define Aid_LocalFail_Lte18_M					0x2166
#define Aid_DrvRvsAmpOnOff_Lte18_S				0x2167
#define Aid_DrvRvsAmpOnOff_Lte18_M				0x2168


#define Aid_RvsAmpFail_Lte26_10M_S				0x216D
#define Aid_RvsAmpFail_Lte26_10M_M				0x216E


#define Aid_DrvRvsAmpOnOff_Lte26_10M_S			0x2171
#define Aid_DrvRvsAmpOnOff_Lte26_10M_M			0x2172
#define Aid_LocalFail_Lte26_10M_S				0x2173
#define Aid_LocalFail_Lte26_10M_M				0x2174


#define Aid_FwdAmpFail_Lte26_20M_10M_S			0x2177
#define Aid_FwdAmpFail_Lte26_20M_10M_M			0x2178



#define Aid_RvsAmpFail_Lte4th_S					0x214E
#define Aid_FwdAmpFail_Lte4th_S					0x2144


#if 0
#define Aid_DrvRvsAmpOnOff_Lte21_S				0x2158
#define Aid_DrvRvsAmpOnOff_Lte21_M				0x2159
#define Aid_DrvRvsAmpOnOff_Lte4th_S				0x215A
#define Aid_DrvRvsAmpOnOff_Lte4th_M				0x215B
#endif


#define Aid_DrvFwdAmpFail_3G_Sector2			0x2115		
#define Aid_DrvFwdAmpFail_3G_Sector3			0x2116		
#define Aid_DrvFwdAmpFail_2G_Sector2			0x2117		
#define Aid_DrvFwdAmpFail_WiBro0_Sector2		0x2119		
#define Aid_DrvFwdAmpFail_WiBro1_Sector2		0x211A		
#define Aid_DrvRvsAmpFail_3G_Sector2			0x211B		
#define Aid_DrvRvsDivAmpFail_3G_Sector2			0x211C		
#define Aid_DrvRvsAmpFail_3G_Sector3			0x211D		
#define Aid_DrvRvsDivAmpFail_3G_Sector3			0x211E		
#define Aid_DrvRvsAmpFail_2G_Sector2			0x211F			
#define Aid_DrvRvsDivAmpFail_2G_Sector2			0x2120		
#define Aid_RvsAmpFail_WiBro_Sector2			0x2121	
#define Aid_RvsDivAmpFail_WiBro_Sector2			0x2122	
#define Aid_LocalFail_3G_Sector2				0x2125		
#define Aid_LocalFail_3G_Sector3				0x2126		
#define Aid_LocalFail_2G_Sector2				0x2127		
#define Aid_LocalFail_WiBro_Sector2				0x2128		
#define Aid_DrvRvsAmpOnOff_3G_Sector2			0x2129		
#define Aid_DrvRvsDivAmpOnOff_3G_Sector2 		0x212A		
#define Aid_DrvRvsAmpOnOff_3G_Sector3			0x212B		
#define Aid_DrvRvsDivAmpOnOff_3G_Sector3 		0x212C		
#define Aid_DrvRvsAmpOnOff_2G_Sector2			0x212D		
#define Aid_DrvRvsDivAmpOnOff_2G_Sector2 		0x212E		
#define Aid_DrvRvsDivAmpOnOff_WiBro0			0x212F	
#define Aid_DrvRvsAmpOnOff_WiBro0_Sector2		0x2130		
#define Aid_DrvRvsDivAmpOnOff_WiBro0_Sector2	0x2131		
#define Aid_FwdPwr_3G_Sector2 				0x2235		
#define Aid_FwdOutUpperLmt_3G_Sector2 		0x2236		
#define Aid_FwdOutLowerLmt_3G_Sector2 		0x2237		
#define Aid_FwdOutAttn_3G_Sector2			0x2238		
#define Aid_FwdPwr_3G_Sector3 				0x2239		
#define Aid_FwdOutUpperLmt_3G_Sector3 		0x223A		
#define Aid_FwdOutLowerLmt_3G_Sector3 		0x223B		
#define Aid_FwdOutAttn_3G_Sector3			0x223C		
#define Aid_FwdPwr_WiBro0_Sector2 			0x223D		
#define Aid_FwdOutUpperLmt_WiBro0_Sector2 	0x223E		
#define Aid_FwdOutLowerLmt_WiBro0_Sector2 	0x223F		
#define Aid_FwdOutAttn_WiBro0_Sector2		0x2240		
#define Aid_FwdPwr_WiBro1_Sector2 			0x2241		
#define Aid_FwdOutUpperLmt_WiBro1_Sector2 	0x2242		
#define Aid_FwdOutLowerLmt_WiBro1_Sector2 	0x2243		
#define Aid_FwdOutAttn_WiBro1_Sector2		0x2244		
#define Aid_FwdPwr_2G_Sector2 				0x2245		
#define Aid_FwdOutUpperLmt_2G_Sector2		0x2246		
#define Aid_FwdOutLowerLmt_2G_Sector2 		0x2247		
#define Aid_FwdOutAttn_2G_Sector2			0x2248	

#define Aid_FwdPwr_WLte21_S					 0x2250	
#define Aid_FwdOutUpperLmt_WLte21_S			 0x2251	
#define Aid_FwdOutLowerLmt_WLte21_S			 0x2252	
#define Aid_FwdOutAttn_WLte21_S				 0x2253	

#define Aid_FwdPwr_WLte21_M					 0x2254	
#define Aid_FwdOutUpperLmt_WLte21_M			 0x2255	
#define Aid_FwdOutLowerLmt_WLte21_M			 0x2256	
#define Aid_FwdOutAttn_WLte21_M				 0x2257	

#define Aid_FwdCalPwr_Lte26_20M_S			 0x2258	
#define Aid_FwdOutDtuAttn_Lte26_20M_S		 0x225B	

#define Aid_FwdCalPwr_Lte26_20M_M			 0x225C	
#define Aid_FwdOutDtuAttn_Lte26_20M_M		 0x225F	


#define Aid_FwdCalPwr_Lte21_S					 0x2260	 
#define Aid_FwdCalPwr_Lte21_M					 0x2261	
#define Aid_FwdCalPwr_3G_M				  		 0x2262	

#define Aid_FwdOutDtuAttn_Lte21_S			 0x2263	 
#define Aid_FwdOutDtuAttn_Lte21_M			 0x2264

#define Aid_FwdOutDtuAttn_3G_M				 0x2265













#if 0

#define Aid_LD0Fail_3rd						0x2300		
#define Aid_PD0Fail_3rd						0x2301		
#define Aid_PD0Pwr_3rd						0x2302		
#define Aid_PD0PwrLowerLmt_3rd				0x2303		
#define Aid_LD1Fail_3rd						0x2304		
#define Aid_PD1Fail_3rd						0x2305		
#define Aid_PD1Pwr_3rd						0x2306	
#define Aid_PD1PwrLowerLmt_3rd				0x2307	
#endif
#define Aid_BandSelect_Lte_Sector2			0x2307	

//	
#define Aid_LD2Fail_3rd						0x2308		
#define Aid_PD2Fail_3rd						0x2309		
#define Aid_PD2Pwr_3rd						0x230A		
#define Aid_PD2PwrLowerLmt_3rd				0x230B	
#define Aid_LD3Fail_3rd						0x230C	
#define Aid_PD3Fail_3rd						0x230D	
#define Aid_PD3Pwr_3rd						0x230E		
#define Aid_PD3PwrLowerLmt_3rd				0x230F	
#define Aid_LD4Fail_3rd						0x2310	
#define Aid_PD4Fail_3rd						0x2311	
#define Aid_PD4Pwr_3rd						0x2312		
#define Aid_PD4PwrLowerLmt_3rd				0x2313		
#define Aid_LD5Fail_3rd						0x2314		
#define Aid_PD5Fail_3rd						0x2315		
#define Aid_PD5Pwr_3rd						0x2316		
#define Aid_PD5PwrLowerLmt_3rd				0x2317	
#define Aid_LD6Fail_3rd						0x2318	
#define Aid_PD6Fail_3rd						0x2319	
#define Aid_PD6Pwr_3rd						0x231A		
#define Aid_PD6PwrLowerLmt_3rd				0x231B		
#define Aid_LD7Fail_3rd						0x231C		
#define Aid_PD7Fail_3rd						0x231D		
#define Aid_PD7Pwr_3rd						0x231E		
#define Aid_PD7PwrLowerLmt_3rd				0x231F		
#define Aid_LD8Fail_3rd						0x2320		
//#define Aid_PD8Fail_3rd						0x2321		
#define	Aid_CWFreq_3G_M				 		0x2321				//?????????????????????
#define	Aid_CWOnOff_3G_M					0x2322

#define Aid_PD8Pwr_3rd						0x2322		
#define	Aid_PacketIndex						0x2323	//#define Aid_PD8PwrLowerLmt_3rd				0x2323
#define Aid_C_DL_ResultSts					0x2324	//#define Aid_LD9Fail_3rd						0x2324
#define Aid_AlarmLogOnOff					0x2325	//#define Aid_PD9Fail_3rd						0x2325
#define Aid_AlarmLogCount					0x2326	//#define Aid_PD9Pwr_3rd						0x2326		
#define Aid_PD9PwrLowerLmt_3rd				0x2327	


#define	Aid_AutoResetSuppression			0x2328
#define	Aid_AutoResetUse					0x2329

#define	Aid_OpticChangeOverOnOff			0x232B
//#define	Aid_RvsSpuriousPayloadUse			0x232C
#define	Aid_RvsSpurious						0x232D
#define	Aid_AutoReset_LinkFail				0x232E
#define	Aid_AutoReset_PDAlarm				0x232F
#define	Aid_AutoReset_DigitalBoard			0x2330

#define Aid_RvsSpuriousPayLoadOnOff			0x2331

#define Aid_SuppressionReset_LinkFail		0x2334		
#define Aid_SuppressionReset_PDAlarm		0x2335
#define Aid_SuppressionReset_DigitalBoard	0x2336

#if 0
#define Aid_PD0Fail_SfpCable_1st			0x2328	
#define Aid_PD1Fail_SfpCable_1st			0x2329	
#define Aid_PD2Fail_SfpCable_1st			0x232A	
#define Aid_PD3Fail_SfpCable_1st			0x232B	
#define Aid_PD0Fail_SfpCable_2nd			0x232C	
#define Aid_PD1Fail_SfpCable_2nd			0x232D	
#define Aid_PD2Fail_SfpCable_2nd			0x232E	
#define Aid_PD3Fail_SfpCable_2nd			0x232F	
#endif
#define Aid_LD0Fail_5G_1st					0x2330		
#define Aid_PD0Fail_5G_1st					0x2331		
#define Aid_PD0Pwr_5G						0x2332		
#define Aid_PD0PwrLowerLmt_5G				0x2333	
#define Aid_LD1Fail_5G_1st					0x2334	
#define Aid_PD1Fail_5G_1st					0x2335	
#define Aid_PD1Pwr_5G						0x2336		
#define Aid_PD1PwrLowerLmt_5G				0x2337	
#define Aid_LD2Fail_5G_1st					0x2338	
#define Aid_PD2Fail_5G_1st					0x2339	
#define Aid_PD2Pwr_5G						0x233A		
#define Aid_PD2PwrLowerLmt_5G				0x233B	
#define Aid_LD3Fail_5G_1st					0x233C	
#define Aid_PD3Fail_5G_1st					0x233D	
#define Aid_PD3Pwr_5G						0x233E		
#define Aid_PD3PwrLowerLmt_5G				0x233F	
#define Aid_LD0Fail_5G_2nd					0x2340	
#define Aid_PD0Fail_5G_2nd					0x2341	
#define Aid_PD0Pwr_5G_2nd					0x2342		
#define Aid_PD0PwrLowerLmt_5G_2nd			0x2343		
#define Aid_LD1Fail_5G_2nd					0x2344		
#define Aid_PD1Fail_5G_2nd					0x2345		
#define Aid_PD1Pwr_5G_2nd					0x2346		
#define Aid_PD1PwrLowerLmt_5G_2nd			0x2347	
#define Aid_LD2Fail_5G_2nd					0x2348	
#define Aid_PD2Fail_5G_2nd					0x2349	
#define Aid_PD2Pwr_5G_2nd					0x234A		
#define Aid_PD2PwrLowerLmt_5G_2nd			0x234B	
#define Aid_LD3Fail_5G_2nd					0x234C	
#define Aid_PD3Fail_5G_2nd					0x234D	
#define Aid_PD3Pwr_5G_2nd					0x234E		
#define Aid_PD3PwrLowerLmt_5G_2nd			0x234F	
#define Aid_LD0Fail_5G_3rd					0x2350	
#define Aid_PD0Fail_5G_3rd					0x2351	
#define Aid_PD0Pwr_5G_3rd					0x2352	
#define Aid_PD0PwrLowerLmt_5G_3rd			0x2353	
#define Aid_LD1Fail_5G_3rd					0x2354	
#define Aid_PD1Fail_5G_3rd					0x2355	
#define Aid_PD1Pwr_5G_3rd					0x2356	
#define Aid_PD1PwrLowerLmt_5G_3rd			0x2357	
#define Aid_LD2Fail_5G_3rd					0x2358	
#define Aid_PD2Fail_5G_3rd					0x2359	
#define Aid_PD2Pwr_5G_3rd					0x235A	
#define Aid_PD2PwrLowerLmt_5G_3rd			0x235B	
#define Aid_LD3Fail_5G_3rd					0x235C	
#define Aid_PD3Fail_5G_3rd					0x235D	
#define Aid_PD3Pwr_5G_3rd					0x235E	
#define Aid_PD3PwrLowerLmt_5G_3rd			0x235F	


#define Aid_RvsOverIn_3G_Sector2			0x240C		
#define Aid_RvsDivOverIn_3G_Sector2			0x240D		
#define Aid_RvsOverIn_3G_Sector3			0x240E		
#define Aid_RvsDivOverIn_3G_Sector3			0x240F		
#define Aid_RvsOverIn_2G_Sector2			0x2410		
#define Aid_RvsDivOverIn_2G_Sector2			0x2411		
#define Aid_RvsDivOverIn_Wibro				0x2412		
#define Aid_RvsDivOverIn_Wibro_Sector2		0x2413		
#define Aid_RvsDivGain_3G					0x2414	
#define Aid_RvsGain_3G_Sector2				0x2415		
#define Aid_RvsDivGain_3G_Sector2			0x2416		
#define Aid_RvsGain_3G_Sector3				0x2417		
#define Aid_RvsDivGain_3G_Sector3			0x2418		
#define Aid_RvsDivGain_2G					0x2419		
#define Aid_RvsDivGain_WiBro1 				0x241A		
#define Aid_RvsGain_2G_Sector2				0x241B		
#define Aid_RvsDivGain_2G_Sector2			0x241C		
#define Aid_RvsGain_WiBro0_Sector2			0x241D		
//#define Aid_RvsDivGain_WiBro1_Sector2 		0x241E	

///////////////////////////////////////////////////////////////////////////////////////////////////////////////
//add Alram Aid -->

//0x23 ~
#define Aid_A_DigtalBD1LinkFail 					0x2300	
#define Aid_A_DigtalBD2LinkFail 					0x2301	
#define Aid_A_ODU0LinkFail 						0x2302	
#define Aid_A_ODU1LinkFail 						0x2303	
#define Aid_A_HUB0LinkFail 						0x2304	
#define Aid_A_HUB1LinkFail 						0x2305	
#define Aid_A_HUB2LinkFail 						0x2306	

//0x24 ~ 

#define Aid_A_LD0Fail_1st						0x2400
#define Aid_A_LD1Fail_1st						0x2401
#define Aid_A_LD2Fail_1st						0x2402
#define Aid_A_LD3Fail_1st						0x2403
#define Aid_A_LD4Fail_1st						0x2404
#define Aid_A_LD5Fail_1st						0x2405
#define Aid_A_LD6Fail_1st						0x2406
#define Aid_A_LD7Fail_1st						0x2407
#define Aid_A_LD8Fail_1st						0x2408
#define Aid_A_LD9Fail_1st						0x2409

#define Aid_A_PD0Fail_1st						0x240A
#define Aid_A_PD1Fail_1st						0x240B
#define Aid_A_PD2Fail_1st						0x240C
#define Aid_A_PD3Fail_1st						0x240D
#define Aid_A_PD4Fail_1st						0x240E
#define Aid_A_PD5Fail_1st						0x240F
#define Aid_A_PD6Fail_1st						0x2410
#define Aid_A_PD7Fail_1st						0x2411
#define Aid_A_PD8Fail_1st						0x2412
#define Aid_A_PD9Fail_1st						0x2413

#define Aid_A_PD0PwrLowerLmt_1st						0x2414
#define Aid_A_PD1PwrLowerLmt_1st						0x2415
#define Aid_A_PD2PwrLowerLmt_1st						0x2416
#define Aid_A_PD3PwrLowerLmt_1st						0x2417
#define Aid_A_PD4PwrLowerLmt_1st						0x2418
#define Aid_A_PD5PwrLowerLmt_1st						0x2419
#define Aid_A_PD6PwrLowerLmt_1st						0x241A
#define Aid_A_PD7PwrLowerLmt_1st						0x241B
#define Aid_A_PD8PwrLowerLmt_1st						0x241C
#define Aid_A_PD9PwrLowerLmt_1st						0x241D

#define Aid_A_LD0Fail_2nd						0x2420
#define Aid_A_LD1Fail_2nd						0x2421
#define Aid_A_LD2Fail_2nd						0x2422
#define Aid_A_LD3Fail_2nd						0x2423
#define Aid_A_LD4Fail_2nd						0x2424
#define Aid_A_LD5Fail_2nd						0x2425
#define Aid_A_LD6Fail_2nd						0x2426
#define Aid_A_LD7Fail_2nd						0x2427
#define Aid_A_LD8Fail_2nd						0x2428
#define Aid_A_LD9Fail_2nd						0x2429

#define Aid_A_PD0Fail_2nd						0x242A
#define Aid_A_PD1Fail_2nd						0x242B
#define Aid_A_PD2Fail_2nd						0x242C
#define Aid_A_PD3Fail_2nd						0x242D
#define Aid_A_PD4Fail_2nd						0x242E
#define Aid_A_PD5Fail_2nd						0x242F
#define Aid_A_PD6Fail_2nd						0x2430
#define Aid_A_PD7Fail_2nd						0x2431
#define Aid_A_PD8Fail_2nd						0x2432
#define Aid_A_PD9Fail_2nd						0x2433

#define Aid_A_PD0PwrLowerLmt_2nd						0x2434
#define Aid_A_PD1PwrLowerLmt_2nd						0x2435
#define Aid_A_PD2PwrLowerLmt_2nd						0x2436
#define Aid_A_PD3PwrLowerLmt_2nd						0x2437
#define Aid_A_PD4PwrLowerLmt_2nd						0x2438
#define Aid_A_PD5PwrLowerLmt_2nd						0x2439
#define Aid_A_PD6PwrLowerLmt_2nd						0x243A
#define Aid_A_PD7PwrLowerLmt_2nd						0x243B
#define Aid_A_PD8PwrLowerLmt_2nd						0x243C
#define Aid_A_PD9PwrLowerLmt_2nd						0x243D

#define Aid_A_LD0Fail_3rd						0x2440
#define Aid_A_LD1Fail_3rd						0x2441
#define Aid_A_LD2Fail_3rd						0x2442
#define Aid_A_LD3Fail_3rd						0x2443
#define Aid_A_LD4Fail_3rd						0x2444
#define Aid_A_LD5Fail_3rd						0x2445
#define Aid_A_LD6Fail_3rd						0x2446
#define Aid_A_LD7Fail_3rd						0x2447
#define Aid_A_LD8Fail_3rd						0x2448
#define Aid_A_LD9Fail_3rd						0x2449

#define Aid_A_PD0Fail_3rd						0x244A
#define Aid_A_PD1Fail_3rd						0x244B
#define Aid_A_PD2Fail_3rd						0x244C
#define Aid_A_PD3Fail_3rd						0x244D
#define Aid_A_PD4Fail_3rd						0x244E
#define Aid_A_PD5Fail_3rd						0x244F
#define Aid_A_PD6Fail_3rd						0x2450
#define Aid_A_PD7Fail_3rd						0x2451
#define Aid_A_PD8Fail_3rd						0x2452
#define Aid_A_PD9Fail_3rd						0x2453

#define Aid_A_PD0PwrLowerLmt_3rd						0x2454
#define Aid_A_PD1PwrLowerLmt_3rd						0x2455
#define Aid_A_PD2PwrLowerLmt_3rd						0x2456
#define Aid_A_PD3PwrLowerLmt_3rd						0x2457
#define Aid_A_PD4PwrLowerLmt_3rd						0x2458
#define Aid_A_PD5PwrLowerLmt_3rd						0x2459
#define Aid_A_PD6PwrLowerLmt_3rd						0x245A
#define Aid_A_PD7PwrLowerLmt_3rd						0x245B
#define Aid_A_PD8PwrLowerLmt_3rd						0x245C
#define Aid_A_PD9PwrLowerLmt_3rd						0x245D
	
#define Aid_PD0Fail_SfpCable_1st						0x2460
#define Aid_PD1Fail_SfpCable_1st						0x2461
#define Aid_PD2Fail_SfpCable_1st						0x2462
#define Aid_PD3Fail_SfpCable_1st						0x2463
#define Aid_PD0Fail_SfpCable_2nd						0x2464
#define Aid_PD1Fail_SfpCable_2nd						0x2465
#define Aid_PD2Fail_SfpCable_2nd						0x2466
#define Aid_PD3Fail_SfpCable_2nd						0x2467

#define Aid_A_LD0Fail_5G_1st						0x2468
#define Aid_A_LD1Fail_5G_1st						0x2469
#define Aid_A_LD2Fail_5G_1st						0x246A
#define Aid_A_LD3Fail_5G_1st						0x246B

#define Aid_A_PD0Fail_5G_1st						0x246C
#define Aid_A_PD1Fail_5G_1st						0x246D
#define Aid_A_PD2Fail_5G_1st						0x246E
#define Aid_A_PD3Fail_5G_1st						0x246F

#define Aid_A_PD0PwrLowerLmt_5G_1st						0x2470
#define Aid_A_PD1PwrLowerLmt_5G_1st						0x2471
#define Aid_A_PD2PwrLowerLmt_5G_1st						0x2472
#define Aid_A_PD3PwrLowerLmt_5G_1st						0x2473

#define Aid_A_LD0Fail_5G_2nd						0x2476
#define Aid_A_LD1Fail_5G_2nd						0x2477
#define Aid_A_LD2Fail_5G_2nd						0x2478
#define Aid_A_LD3Fail_5G_2nd						0x2479

#define Aid_A_PD0Fail_5G_2nd						0x247A
#define Aid_A_PD1Fail_5G_2nd						0x247B
#define Aid_A_PD2Fail_5G_2nd						0x247C
#define Aid_A_PD3Fail_5G_2nd						0x247D

#define Aid_A_PD0PwrLowerLmt_5G_2nd						0x247E
#define Aid_A_PD1PwrLowerLmt_5G_2nd						0x247F
#define Aid_A_PD2PwrLowerLmt_5G_2nd						0x2500
#define Aid_A_PD3PwrLowerLmt_5G_2nd						0x2501

#define Aid_A_LD0Fail_5G_3rd						0x2504
#define Aid_A_LD1Fail_5G_3rd						0x2505
#define Aid_A_LD2Fail_5G_3rd						0x2506
#define Aid_A_LD3Fail_5G_3rd						0x2507

#define Aid_A_PD0Fail_5G_3rd						0x2508
#define Aid_A_PD1Fail_5G_3rd						0x2509
#define Aid_A_PD2Fail_5G_3rd						0x250A
#define Aid_A_PD3Fail_5G_3rd						0x250B


#define Aid_A_PD0PwrLowerLmt_5G_3rd						0x250C
#define Aid_A_PD1PwrLowerLmt_5G_3rd						0x250D
#define Aid_A_PD2PwrLowerLmt_5G_3rd						0x250E
#define Aid_A_PD3PwrLowerLmt_5G_3rd						0x250F
/*
#define Aid_A_RvsOverIn_3G  					0x2557
#define Aid_A_RvsDivOverIn_3G					0x255E
#define Aid_A_RvsOverIn_2G					0x2558
#define Aid_A_RvsDivOverIn_2G					0x255F
#define Aid_A_RvsOverIn_WiBro					0x2559
#define Aid_A_RvsDivOverIn_WiBro				0x2560

#define Aid_A_RvsOverIn_3G_Sector2   					0x255A
#define Aid_A_RvsDivOverIn_3G_Sector2 					0x2561
#define Aid_A_RvsOverIn_3G_Sector3 					0x255B
#define Aid_A_RvsDivOverIn_3G_Sector3 					0x2562


#define Aid_A_RvsOverIn_2G_Sector2   					0x255C
#define Aid_A_RvsDivOverIn_2G_Sector2 					0x2563
#define Aid_A_RvsOverIn_WiBro_Sector2					0x255D
#define Aid_A_RvsDivOverIn_WiBro_Sector2				0x2564
*/

//Add bkn - 0x251E ~
#define Aid_A_BIP0Fail_5G_1st					0x251E
#define Aid_A_BIP1Fail_5G_1st					0x251F
#define Aid_A_BIP2Fail_5G_1st					0x2520
#define Aid_A_BIP3Fail_5G_1st					0x2521
#define Aid_A_BIP0Fail_5G_2nd					0x2522
#define Aid_A_BIP1Fail_5G_2nd					0x2523
#define Aid_A_BIP2Fail_5G_2nd					0x2524
#define Aid_A_BIP3Fail_5G_2nd					0x2525
#define Aid_A_BIP0Fail_5G_3rd					0x2526
#define Aid_A_BIP1Fail_5G_3rd					0x2527
#define Aid_A_BIP2Fail_5G_3rd					0x2528
#define Aid_A_BIP3Fail_5G_3rd					0x2529

#define Aid_A_BIP0Fail_1st					0x252A
#define Aid_A_BIP1Fail_1st					0x252B
#define Aid_A_BIP2Fail_1st					0x252C
#define Aid_A_BIP3Fail_1st					0x252D
#define Aid_A_BIP4Fail_1st					0x252E
#define Aid_A_BIP5Fail_1st					0x252F
#define Aid_A_BIP6Fail_1st					0x2530
#define Aid_A_BIP7Fail_1st					0x2531
#define Aid_A_BIP8Fail_1st					0x2532
#define Aid_A_BIP9Fail_1st					0x2533

#define Aid_A_BIP0Fail_2nd					0x2534
#define Aid_A_BIP1Fail_2nd					0x2535
#define Aid_A_BIP2Fail_2nd					0x2536
#define Aid_A_BIP3Fail_2nd					0x2537
#define Aid_A_BIP4Fail_2nd					0x2538
#define Aid_A_BIP5Fail_2nd					0x2539
#define Aid_A_BIP6Fail_2nd					0x253A
#define Aid_A_BIP7Fail_2nd					0x253B
#define Aid_A_BIP8Fail_2nd					0x253C
#define Aid_A_BIP9Fail_2nd					0x253D

#define Aid_A_BIP0Fail_3rd					0x253E
#define Aid_A_BIP1Fail_3rd					0x253F
#define Aid_A_BIP2Fail_3rd					0x2540
#define Aid_A_BIP3Fail_3rd					0x2541
#define Aid_A_BIP4Fail_3rd					0x2542
#define Aid_A_BIP5Fail_3rd					0x2543
#define Aid_A_BIP6Fail_3rd					0x2544
#define Aid_A_BIP7Fail_3rd					0x2545
#define Aid_A_BIP8Fail_3rd					0x2546
#define Aid_A_BIP9Fail_3rd					0x2547

#define Aid_A_BIP0Fail_SfpCable_1st			0x2548
#define Aid_A_BIP1Fail_SfpCable_1st			0x2549
#define Aid_A_BIP0Fail_SfpCable_2nd			0x254A
#define Aid_A_BIP1Fail_SfpCable_2nd			0x254B

#define Aid_A_BIP0Fail_SfpCable_1st_ODU		0x254C
#define Aid_A_BIP1Fail_SfpCable_1st_ODU		0x254D
#define Aid_A_BIP0Fail_SfpCable_2nd_ODU		0x254E
#define Aid_A_BIP1Fail_SfpCable_2nd_ODU		0x254F


#define Aid_A_RvsOverIn_3G  				0x2657
#define Aid_A_RvsOverIn_2G					0x2658
#define Aid_A_RvsOverIn_WiBro				0x2659
#define Aid_A_RvsOverIn_3G_Sector2   		0x265A
#define Aid_A_RvsOverIn_2G_Sector2   		0x265B
#define Aid_A_RvsOverIn_WiBro_Sector2		0x265C
#define Aid_A_RvsOverIn_3G_Sector3 			0x265D

#define Aid_A_RvsDivOverIn_3G				0x265E
#define Aid_A_RvsDivOverIn_2G				0x265F
#define Aid_A_RvsDivOverIn_WiBro			0x2660
#define Aid_A_RvsDivOverIn_3G_Sector2 		0x2661
#define Aid_A_RvsDivOverIn_2G_Sector2 		0x2662
#define Aid_A_RvsDivOverIn_WiBro_Sector2	0x2663
#define Aid_A_RvsDivOverIn_3G_Sector3 		0x2664


#define Aid_A_FwdOutUpperLmt_3G 			0x262D
#define Aid_A_FwdOutUpperLmt_2G 			0x262E
#define Aid_A_FwdOutUpperLmt_WiBro 			0x262F
#define Aid_A_FwdOutUpperLmt_MIMO 			0x2630

#define Aid_A_FwdOutUpperLmt_3G_Sector2		0x2631
#define Aid_A_FwdOutUpperLmt_2G_Sector2 	0x2632
#define Aid_A_FwdOutUpperLmt_WiBro_Sector2 	0x2633
#define Aid_A_FwdOutUpperLmt_MIMO_Sector2 	0x2634
#define Aid_A_FwdOutUpperLmt_3G_Sector3		0x2635

#define Aid_A_FwdOutLowerLmt_3G 			0x2636
#define Aid_A_FwdOutLowerLmt_2G 			0x2637
#define Aid_A_FwdOutLowerLmt_WiBro 			0x2638
#define Aid_A_FwdOutLowerLmt_MIMO 			0x2639

#define Aid_A_FwdOutLowerLmt_3G_Sector2		0x263A
#define Aid_A_FwdOutLowerLmt_2G_Sector2 	0x263B
#define Aid_A_FwdOutLowerLmt_WiBro_Sector2 	0x263C
#define Aid_A_FwdOutLowerLmt_MIMO_Sector2 	0x263D
#define Aid_A_FwdOutLowerLmt_3G_Sector3		0x263E


#define Aid_A_FwdAmpOvrPwrFail_3G           0x2700
#define Aid_A_FwdAmpHighTempFail_3G         0x2709
#if 0
#define Aid_A_FwdAmpVSWRFail_3G             0x2712
#define Aid_A_FwdAmpOnOff_3G                0x273D
#endif

#if 1
#define Aid_A_FwdAmpVSWRFail_3G             0x273D
#define Aid_A_FwdAmpOnOff_3G                0x2712
#endif

#define Aid_A_FwdAmpLinkFail_3G             0x271B
#define Aid_A_FwdAmpDCFail_3G               0x2722
#define Aid_A_FwdAmpDeviceFail_3G           0x2734

#define Aid_A_FwdAmpOvrPwrFail_2G			0x2701
#define Aid_A_FwdAmpHighTempFail_2G			0x270A
#define Aid_A_FwdAmpVSWRFail_2G				0x273E
#define Aid_A_FwdAmpOnOff_2G				0x2713
#define Aid_A_FwdAmpLinkFail_2G				0x271C
#define Aid_A_FwdAmpDCFail_2G				0x2723
#define Aid_A_FwdAmpDeviceFail_2G			0x2735

#define Aid_A_FwdAmpOvrPwrFail_WiBro		0x2702
#define Aid_A_FwdAmpHighTempFail_WiBro		0x270B
#define Aid_A_FwdAmpVSWRFail_WiBro			0x273F
#define Aid_A_FwdAmpOnOff_WiBro				0x2714
#define Aid_A_FwdAmpLinkFail_WiBro			0x271D
#define Aid_A_FwdAmpDCFail_WiBro			0x2724
#define Aid_A_FwdAmpDeviceFail_WiBro		0x2736

#define Aid_A_FwdAmpOvrPwrFail_WiBro_MIMO	0x2703
#define Aid_A_FwdAmpHighTempFail_WiBro_MIMO	0x270C
#define Aid_A_FwdAmpVSWRFail_WiBro_MIMO		0x2740
#define Aid_A_FwdAmpOnOff_WiBro_MIMO		0x2715
#define Aid_A_FwdAmpDCFail_WiBro_MIMO		0x2725
#define Aid_A_FwdAmpDeviceFail_WiBro_MIMO	0x2737

#define Aid_A_FwdAmpOvrPwrFail_3G_Sector2               0x2704
#define Aid_A_FwdAmpHighTempFail_3G_Sector2            	0x270D
#define Aid_A_FwdAmpVSWRFail_3G_Sector2                	0x2741
#define Aid_A_FwdAmpOnOff_3G_Sector2                   	0x2716
#define Aid_A_FwdAmpLinkFail_3G_Sector2                	0x271E
#define Aid_A_FwdAmpDCFail_3G_Sector2                  	0x2726
#define Aid_A_FwdAmpDeviceFail_3G_Sector2              	0x2738

#define Aid_A_FwdAmpOvrPwrFail_2G_Sector2				0x2705
#define Aid_A_FwdAmpHighTempFail_2G_Sector2				0x270E
#define Aid_A_FwdAmpVSWRFail_2G_Sector2					0x2742
#define Aid_A_FwdAmpOnOff_2G_Sector2					0x2717
#define Aid_A_FwdAmpLinkFail_2G_Sector2					0x271F
#define Aid_A_FwdAmpDCFail_2G_Sector2					0x2727
#define Aid_A_FwdAmpDeviceFail_2G_Sector2				0x2739

#define Aid_A_FwdAmpOvrPwrFail_WiBro_Sector2			0x2706
#define Aid_A_FwdAmpHighTempFail_WiBro_Sector2			0x270F
#define Aid_A_FwdAmpVSWRFail_WiBro_Sector2				0x2743
#define Aid_A_FwdAmpOnOff_WiBro_Sector2					0x2718
#define Aid_A_FwdAmpLinkFail_WiBro_Sector2				0x2720
#define Aid_A_FwdAmpDCFail_WiBro_Sector2				0x2728
#define Aid_A_FwdAmpDeviceFail_WiBro_Sector2			0x273A

#define Aid_A_FwdAmpOvrPwrFail_WiBro_MIMO_Sector2		0x2707
#define Aid_A_FwdAmpHighTempFail_WiBro_MIMO_Sector2		0x2710
#define Aid_A_FwdAmpVSWRFail_WiBro_MIMO_Sector2			0x2744
#define Aid_A_FwdAmpOnOff_WiBro_MIMO_Sector2			0x2719
#define Aid_A_FwdAmpDCFail_WiBro_MIMO_Sector2			0x2729
#define Aid_A_FwdAmpDeviceFail_WiBro_MIMO_Sector2		0x273B

#define Aid_A_FwdAmpOvrPwrFail_3G_Sector3               0x2708
#define Aid_A_FwdAmpHighTempFail_3G_Sector3            	0x2711
#define Aid_A_FwdAmpVSWRFail_3G_Sector3                 0x2745
#define Aid_A_FwdAmpOnOff_3G_Sector3                    0x271A
#define Aid_A_FwdAmpLinkFail_3G_Sector3                 0x2721
#define Aid_A_FwdAmpDCFail_3G_Sector3                   0x272A
#define Aid_A_FwdAmpDeviceFail_3G_Sector3               0x273C

//<----end
////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#define Aid_PDPwr_1st							0x241E
#define Aid_PDPwr_2nd 							0x243E
#define Aid_PDPwr_3rd							0x245E


#define Aid_PDPwrLowerLmt_1st					0x241F
#define Aid_PDPwrLowerLmt_2nd 					0x243F
#define Aid_PDPwrLowerLmt_3rd					0x245F

#define Aid_PDPwr_5G_1st						0x2474
#define Aid_PDPwr_5G_2nd 						0x2502
#define Aid_PDPwr_5G_3rd						0x2510

#define Aid_PDPwrLowerLmt_5G_1st				0x2475	
#define Aid_PDPwrLowerLmt_5G_2nd				0x2503
#define Aid_PDPwrLowerLmt_5G_3rd				0x2511
////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#define Aid_DigtalBD1LinkFail 					0x2500	
#define Aid_DigtalBD2LinkFail 					0x2501	
#define Aid_ODU0LinkFail 						0x2502	
#define Aid_ODU1LinkFail 						0x2503	
#define Aid_HUB0LinkFail 						0x2504	
#define Aid_HUB1LinkFail 						0x2505	
#define Aid_HUB2LinkFail 						0x2506	

#define Aid_SfpLdWaveLengthInfo10Branch_1st		0x2512
#define Aid_SfpLdWaveLengthInfo10Branch_2nd		0x2513	
#define Aid_SfpLdWaveLengthInfo10Branch_3rd		0x2514	
#define Aid_SfpLdWaveLengthInfo5G4Branch_1st	0x2515	
#define Aid_SfpLdWaveLengthInfo5G4Branch_2nd 	0x2516		
#define Aid_SfpLdWaveLengthInfo5G4Branch_3rd 	0x2517	


#define Aid_FwdInPwr							0x261E	
#define Aid_FwdInUpperLmt						0x261F	
#define Aid_FwdInLowerLmt						0x2620	
#define Aid_FwdInAtt							0x2621	
#define Aid_FwdALCInAtt							0x2622	

#define Aid_MhsFwdInPwr_Sector2				    0x2623
#define Aid_MhsFwdInUpperLmt_Sector2            0x2624
#define Aid_MhsFwdInLowerLmt_Sector2            0x2625
#define Aid_MhsFwdAtten_Sector2				    0x2626
#define Aid_MhsFwdALCAtten_Sector2				0x2627
#define Aid_MhsFwdInPwr_Sector3				    0x2628
#define Aid_MhsFwdInUpperLmt_Sector3			0x2629
#define Aid_MhsFwdInLowerLmt_Sector3			0x262A
#define Aid_MhsFwdAtten_Sector3				    0x262B
#define Aid_MhsFwdALCAtten_Sector3				0x262C


#define Aid_FwdPwr 								0x263F	

#define Aid_MhsRvsAtten_Sector2				    0x2666
#define Aid_MhsRvsAtten_Sector3				    0x2667

#define Aid_FwdOutUpperLmt	 					0x2640
#define Aid_FwdOutLowerLmt						0x2641	
#define Aid_FwdOutAttn							0x2642	

#define Aid_MhsRvsAtt0								0x2665
#define Aid_MhsRvsAtt1								0x2668

#define Aid_MhsRvsAtt0_Sector2						0x2666
#define Aid_MhsRvsAtt0_Sector3						0x2667

#define Aid_MhsRvsAtt1_Sector2						0x2669
#define Aid_MhsRvsAtt1_Sector3						0x266A

#define Aid_MhsRvs0OutUpperLmt_Sector2				0x266C
#define Aid_MhsRvs0OutUpperLmt_Sector3				0x266D

#define Aid_MhsRvs1OutUpperLmt_Sector2				0x266F
#define Aid_MhsRvs1OutUpperLmt_Sector3				0x2670

#define Aid_MhsRvs0OutUpperLmt						0x266B
#define Aid_MhsRvs1OutUpperLmt						0x266E

//#define Aid_MhsRvs0OutUpperLmt_Sector2				0x2669
//#define Aid_MhsRvs0OutUpperLmt_Sector3				0x266A

#define Aid_MhsRvs0OutPwr							0x2671
#define Aid_MhsRvs1OutPwr							0x2674

#define Aid_MhsRvs0OutPwr_Sector2					0x2672
#define Aid_MhsRvs0OutPwr_Sector3					0x2673

#define Aid_MhsRvs1OutPwr_Sector2					0x2675
#define Aid_MhsRvs1OutPwr_Sector3					0x2676

#define Aid_RvsGainSts							0x2677	
#define Aid_RvsDivGainSts						0x2678	

#define	Aid_DAC_FwdAtt							0x267C
#define	Aid_DAC_RvsGain							0x267D

#define Aid_AmpManufacture						0x2746	

#define Aid_AmpCapability	 					0x2747
#define Aid_AmpSerial							0x2748	
#define Aid_AmpSwVer							0x2749	
#define Aid_AmpOffCause							0x274A	
#define Aid_ApdVersion							0x274B	
#define Aid_DpdMdlAlmReason						0x274C	


#define Aid_FwdAmpOnOff_3G_Sector1				0x2712
#define Aid_FwdAmpOnOff_2G_Sector1 				0x2713	
#define Aid_FwdAmpOnOff_WiBro0_Sector1 			0x2714	
#define Aid_FwdAmpOnOff_WiBro1_Sector1 			0x2715	
#define Aid_FwdAmpOnOff_3G_Sector2 				0x2716	
#define Aid_FwdAmpOnOff_2G_Sector2				0x2717
#define Aid_FwdAmpOnOff_WiBro0_Sector2			0x2718
#define Aid_FwdAmpOnOff_WiBro1_Sector2			0x2719
#define Aid_FwdAmpOnOff_3G_Sector3				0x271A

#define Aid_FwdAmpReset_3G_Sector1				0x272B
#define Aid_FwdAmpReset_2G_Sector1 				0x272C	
#define Aid_FwdAmpReset_WiBro0_Sector1 			0x272D	
#define Aid_FwdAmpReset_WiBro1_Sector1 			0x272E	
#define Aid_FwdAmpReset_3G_Sector2 				0x272F	
#define Aid_FwdAmpReset_2G_Sector2				0x2730
#define Aid_FwdAmpReset_WiBro0_Sector2			0x2731
#define Aid_FwdAmpReset_WiBro1_Sector2			0x2732
#define Aid_FwdAmpReset_3G_Sector3				0x2733

#define	Aid_DelaySet_Lte18				0x201C
#define	Aid_DelayMeasuredValue_Lte18	0x201D
#define	Aid_DelayOffsetSet_LteA			0x201E

#define Aid_RoFwdOffsetAttn				0x2227


#define	Aid_CWOnOff_Lte18_S				0x2308
#define	Aid_CWOnOff_Lte18_M				0x2309
#define	Aid_CWFreq_Lte18_S				0x230A
#define	Aid_CWFreq_Lte18_M				0x230B

#define	Aid_RvsMDLSelfTestCtrl			0x230E
#define	Aid_RvsMDLSelfTestTime			0x230F
#define	Aid_RvsMDLSelfTestResult		0x2310
#define	Aid_DigitalBDReset				0x2314

#define Aid_CWOnOff_Lte21_S				0x2315	
#define Aid_CWOnOff_Lte21_M				0x2316	
#define Aid_CWOnOff_Lte26_20M_S			0x2317	
#define Aid_CWOnOff_Lte26_20M_M			0x2318	

#define Aid_CWFreq_Lte21_S				0x2319	
#define Aid_CWFreq_Lte21_M				0x231A	
#define Aid_CWFreq_Lte26_20M_S			0x231B	
#define Aid_CWFreq_Lte26_20M_M			0x231C	

#define Aid_StatsBasePeriod				0x2378		
#define Aid_StatsReportPeriod			0x2379		
#define Aid_StatsStartTime				0x237A 		
#define Aid_FwUpdateTime				0x237B
#define Aid_SuppressionAlm				0x237C	

#define Aid_Rvs0OutPwr_Lte21			0x2800	
#define Aid_Rvs1OutPwr_Lte21			0x2801	

#define Aid_Rvs0OutPwr_Lte26_20M		0x2802
#define Aid_Rvs1OutPwr_Lte26_20M		0x2803	

#define Aid_Rvs0OutPwr_Lte21_Sec2		0x2804
#define Aid_Rvs1OutPwr_Lte21_Sec2		0x2805	

#define Aid_Rvs0OutPwr_Lte26_Sec2		0x2806
#define Aid_Rvs1OutPwr_Lte26_Sec2		0x2807	

#define Aid_Rvs0Attn_Lte21				0x2810	
#define Aid_Rvs1Attn_Lte21				0x2811	

#define Aid_Rvs0Attn_Lte26_20M				0x2812	
#define Aid_Rvs1Attn_Lte26_20M				0x2813	

#define Aid_Rvs0Attn_Lte26_Sec2		0x2816	
#define Aid_Rvs1Attn_Lte26_Sec2		0x2817	


#define Aid_RvsGain_Lte21_S 			0x2818	
#define Aid_RvsGain_Lte21_M 			0x2819	
#define Aid_RvsGain_Lte26_20M_S 			0x281A	
#define Aid_RvsGain_Lte26_20M_M 			0x281B	
#define Aid_RvsGain_3G_M 				0x281C	

#define Aid_RvsGainBalance_Lte21_S 		0x281D	
#define Aid_RvsGainBalance_Lte21_M 		0x281E	
#define Aid_RvsGainBalance_Lte26_20M_S 		0x281F	
#define Aid_RvsGainBalance_Lte26_20M_M 		0x2820	

#define Aid_RvsOverIn_WLte21_S			0x2821 
#define Aid_RvsOverIn_WLte21_M			0x2822 
#define Aid_RvsOverIn_Lte26_20M_S		0x2823 
#define Aid_RvsOverIn_Lte26_20M_M		0x2824

#define Aid_RvsGainBalance_Lte18_S		0x286F 
#define Aid_RvsGainBalance_Lte18_M		0x2870 

#define Aid_RvsOverIn_Lte18_S			0x2871 
#define Aid_RvsOverIn_Lte18_M			0x2872


#define	Aid_RvsPathSel_2G				0x2875			

#define Aid_CWOnOff_Lte26_10M_S			0x2876
#define Aid_CWOnOff_Lte26_10M_M			0x2877 
#define Aid_CWFreq_Lte26_10M_S			0x2878 
#define Aid_CWFreq_Lte26_10M_M			0x2879 

#define Aid_RvsGain_Lte26_10M_S 			0x287A
#define Aid_RvsGain_Lte26_10M_M 			0x287B 
#define Aid_RvsGainBalance_Lte26_10M_S		0x287C 
#define Aid_RvsGainBalance_Lte26_10M_M		0x287D 


#define Aid_RvsOverIn_Lte26_10M_S		0x287E 
#define Aid_RvsOverIn_Lte26_10M_M		0x287F 
	

#define Aid_MhsRoRcuDlState				0x2B30
#define Aid_MhsRoDtuFwDlState			0x2B31
#define Aid_MhsRoDtuFpga1DlState		0x2B32
#define Aid_MhsRoDtuFpga2DlState		0x2B33

#define Aid_AmpDlState_2G_Lte08_S		0x2B36
#define Aid_AmpDlState_Lte08_M			0x2B38
#define Aid_AmpDlState_Lte18_S			0x2B39
#define Aid_AmpDlState_Lte18_M			0x2B3A

#define Aid_AmpDlState_WLte21_S			0x2B3B
#define Aid_AmpDlState_WLte21_M			0x2B3C
#define Aid_AmpDlState_Lte26_S			0x2B3D
#define Aid_AmpDlState_Lte26_M			0x2B3E


#define Aid_MhsRoDtuFwDlState_M			0x2B53
#define Aid_MhsRoDtuFpga1DlState_M		0x2B54
#define Aid_PsuDlState					0x2B55
#define	Aid_RvsSpuriousPayloadUse		0x2B56

#define	Aid_CWOnOff_2G_M				0x2B5A
#define	Aid_CWFreq_2G_M					0x2B59

#define Aid_RvsMDLSelfTestGainResult	0x2B5E		//2017-03-13
#if 1	//2018-05-29 2018 PNCR	//2017-11-29
#define	Aid_HardClippingCntInit			0x2B5F
#define	Aid_LofCntInit					0x2B60
#define Aid_SuppressionReset_RvsSpurious 0x2B61		//2018-04-18 Rvs Spurios Supperssion
#endif /* NEVER */
#define	Aid_PayloadOffNotiAlm			0x2B62		//2025 pncr 25-12-03

#define Aid_SpfVccBr0					0x2C00
#define Aid_SpfVccExt0					0x2C09
#define Aid_SpfTxBiasBr0				0x2C0B
#define Aid_SpfTxBiasExt0				0x2C14


#define Aid_Rvs0OutPwr_Lte26_10M 			0x2D00
#define Aid_Rvs1OutPwr_Lte26_10M 			0x2D01

#define Aid_Rvs0OutPwr_Lte26_10M_Sec2 		0x2D02
#define Aid_Rvs1OutPwr_Lte26_10M_Sec2 		0x2D03

#define Aid_Rvs0Attn_Lte26_10M  	 		0x2D08
#define Aid_Rvs1Attn_Lte26_10M  	 		0x2D09

#define Aid_Rvs0Attn_Lte26_10M_Sec2  	 	0x2D0A
#define Aid_Rvs1Attn_Lte26_10M_Sec2  	 	0x2D0B	

#define Aid_AirSpurious					0x2D0C		//2016-05-30
#define Aid_AirSpuriousPath				0x2D0D		//2016-05-30
#define Aid_IntSpurious					0x2D0E		//2016-05-30
#define Aid_IntSpuriousPath				0x2D0F		//2016-05-30

#define Aid_RvsPathSel_WiBro			0x2D1F
#define Aid_RvsPathSel_Lte08			0x2D20
#define Aid_RvsPathSel_Lte18			0x2D21
#define Aid_RvsPathSel_Lte21			0x2D22
#define Aid_RvsPathSel_Lte26_20M		0x2D23
#define Aid_RvsPathSel_Lte26_10M		0x2D24

#define Aid_RvsGain_2G_M				0x2D2C

#if 1	//2021-09-24
#define Aid_Rssi_Lte08_S				0x2D30	
#define Aid_Rssi_Lte18_S				0x2D31	
#define Aid_Rssi_3G_S					0x2D32	//2021-09-24:11-25	
#define Aid_Rssi_Lte21_S				0x2D33	//2021-09-24:11-25	#define Aid_Rssi_WLte21_S				0x2D33	
#define Aid_Rssi_Lte26_20M_S			0x2D34	
#define Aid_Rssi_Lte26_10M_S			0x2D35	
#define Aid_Rssi_Lte08_M				0x2D36	
#define Aid_Rssi_Lte18_M				0x2D37	
#define Aid_Rssi_Lte21_M				0x2D38	//2021-09-24:11-25	#define Aid_Rssi_WLte21_M				0x2D38	
#define Aid_Rssi_Lte26_20M_M			0x2D39	
#define Aid_Rssi_Lte26_10M_M			0x2D3A	

#define Aid_Rssi_High_Lte08_S			0x2D3B	
#define Aid_Rssi_High_Lte18_S			0x2D3C	
#define Aid_Rssi_High_3G_S				0x2D3D	//2021-09-24:11-25	
#define Aid_Rssi_High_Lte21_S			0x2D3E	//2021-09-24:11-25	#define Aid_Rssi_High_WLte21_S			0x2D3E	
#define Aid_Rssi_High_Lte26_20M_S		0x2D3F	
#define Aid_Rssi_High_Lte26_10M_S		0x2D40	
#define Aid_Rssi_High_Lte08_M			0x2D41	
#define Aid_Rssi_High_Lte18_M			0x2D42	
#define Aid_Rssi_High_Lte21_M			0x2D43	//2021-09-24:11-25	#define Aid_Rssi_High_WLte21_M			0x2D43	
#define Aid_Rssi_High_Lte26_20M_M		0x2D44	
#define Aid_Rssi_High_Lte26_10M_M		0x2D45	

#define Aid_Rssi_High_ContinueTime		0x2D46	
#define Aid_Rssi_High_Mode				0x2D47	

#define Aid_Rssi_3G_M					0x2D48	//2021-09-24:11-25	
#define Aid_Rssi_High_3G_M				0x2D49	//2021-09-24:11-25	
#endif 



#define Aid_FwdCalPwr_Lte26_10M_S		0x2E14
#define Aid_FwdOutDtuAttn_Lte26_10M_S	0x2E17
#define Aid_FwdCalPwr_Lte26_10M_M		0x2E18
#define Aid_FwdOutDtuAttn_Lte26_10M_M	0x2E1B

#define Aid_FwdPwr_Lte26_20M_10M_S			0x2E1C
#define Aid_FwdOutUpperLmt_Lte26_20M_10M_S	0x2E1D
#define Aid_FwdOutLowerLmt_Lte26_20M_10M_S	0x2E1E
#define Aid_FwdOutAttn_Lte26_20M_10M_S		0x2E1F

#define Aid_FwdPwr_Lte26_20M_10M_M			0x2E20
#define Aid_FwdOutUpperLmt_Lte26_20M_10M_M	0x2E21
#define Aid_FwdOutLowerLmt_Lte26_20M_10M_M	0x2E22
#define Aid_FwdOutAttn_Lte26_20M_10M_M		0x2E23

#define Aid_FwdOutDtuAttn_Lte18_S			0x2E24
#define Aid_FwdOutDtuAttn_Lte18_M			0x2E25

#define Aid_FwdOutVariAttn_WLte21_S			0x2E26
#define Aid_FwdOutVariAttn_WLte21_M			0x2E27
#define Aid_FwdOutVariAttn_2G_Lte08_S		0x2E28
#define Aid_FwdOutVariAttn_Lte08_M			0x2E29
#define Aid_FwdOutVariAttn_Lte18_S			0x2E2A
#define Aid_FwdOutVariAttn_Lte18_M			0x2E2B
#define Aid_FwdOutVariAttn_Lte26_20M_10M_S	0x2E2C
#define Aid_FwdOutVariAttn_Lte26_20M_10M_M	0x2E2D

#define Aid_FwdOutDtuAttn_Lte08_M		0x2E30

///////////////////////////////////////////////////////
#define Aid_TempCompOnOff				0xA000
#define	Aid_TempOffset					0xA001
#define	Aid_FAN_Auto					0xA002
#define	Aid_FANOnOff					0xA003
#define	Aid_FANOnAction					0xA004
#define	Aid_FANOffAction			  	0xA005
#define	Aid_RCUAddVer					0xA006
#define	Aid_ODUVer						0xA007
#define	Aid_FPGAVer						0xA008
#define	Aid_DPDVer_2G					0xA009
#define	Aid_DPDVer_3G					0xA00A
#define	Aid_DPDVer_Wibro0				0xA00b
#define	Aid_DPDVer_Wibro1				0xA00c
#define Aid_AlarmMask					0xA00D
#define	Aid_LEDAlarm					0xA00e
#define	Aid_ModemMINNumber				0xA00f
#define	Aid_ESNCheck					0xA010
#define	Aid_ModemOnOff					0xA011	
#define	Aid_ModuleAlarm					0xA012
#define	Aid_ModuleTemp					0xA013
#define	Aid_TableSts					0xA014
#define Aid_StsConSts					0xA015
#ifdef NEVER
#define	Aid_FAN2_Auto					0xA016
#define	Aid_FAN2OnOff					0xA017
#define	Aid_FAN2OnAction				0xA018
#define	Aid_FAN2OffAction				0xA019
#endif /* NEVER */
#define	Aid_FPGAVer1					0xA01A
#define	Aid_IPInfor						0xA024
#define	Aid_CommType					0xA025



#define Aid_ApdDpdVer				 	0xA02C
#define Aid_FpgaFrameID				 	0xA02D
#define Aid_RcuIP				 		0xA02E
#define Aid_RcuMac					 	0xA02F
#define Aid_FpgaIP				 		0xA030
#define Aid_FpagMac				 		0xA031
#define Aid_IDStatus				 	0xA032
#define Aid_Note						0xA056
#define Aid_OduIP						0xA057
#define Aid_OduMac						0xA058
#define Aid_EAIUIP						0xA059
#define Aid_EAIUMac						0xA05A	
#define Aid_RectifierIP					0xA05B
#define Aid_RectifierMac				0xA05C	
#define Aid_ODUFrameID					0xA05D	
#define Aid_DigPwrVolt					0xA05F
#define Aid_EAIUTemp1					0xA060
#define Aid_EAIUTemp2					0xA061
#define Aid_DacsFanSpeed1				0xA062
#define Aid_DacsFanSpeed2				0xA063
#define Aid_PasFanSpeed					0xA064
#define Aid_PauSwSts					0xA065
#define Aid_EAIUReset					0xA066
#define Aid_DacsFanSpeed1Alarm			0xA067
#define Aid_DacsFanSpeed2Alarm			0xA068
#define Aid_PasFanSpeedAlarm			0xA069
#define Aid_HubFanSpeedAlarm			0xA06A
#define Aid_DoorOpenFrontAlarm			0xA06B
#define Aid_DoorOpenRearAlarm			0xA06C
#define Aid_FireAlarm					0xA06D
#define Aid_FloodAlarm					0xA06E
#define Aid_ACSPDAlarm					0xA06F
#define Aid_BatteryMCBAlarm				0xA070
#define Aid_AcInVolt					0xA071
#define Aid_DcOutVolt					0xA072
#define Aid_BatteryVolt					0xA073
#define Aid_LoadCurrent					0xA074
#define Aid_BatteryCurrent				0xA075
#define Aid_UvAcAlarm					0xA076
#define Aid_DcOvAlarm					0xA077
#define Aid_DcUvAlarm					0xA078
#define Aid_DcOcAlarm					0xA079
#define Aid_BatteryLowAlarm				0xA07A
#define Aid_DcDcConverterAlarm			0xA07B
#define Aid_ModuleFail					0xA07C
#define Aid_INT_RectifierLinkFail		0xA07D
#define Aid_L2Reset						0xA07E
#define Aid_VLANOnOff					0xA080
#define Aid_RedundancyStsRCM			0xA081 
#define Aid_RedundancyStsDIG			0xA082


#define Aid_Systemdatetime_Hidden		0xA083

#define Aid_BatteyType					0xA084

#define	Aid_Memo						0xA085		//2014-01-14

#define	Aid_GuiID						0xA086		
#define	Aid_GuiPassWord					0xA087		
#define	Aid_FrameIdTxSend				0xA088		
#define	Aid_FrameIdRxRecv				0xA08B		
#define	Aid_FrameIdRxSend				0xA08C		
#define	Aid_NodeName					0xA08D		

#define	Aid_DtuFanAlm					0xA091		

#define	Aid_TotalSumPwr					0xA092
#define	Aid_RealPwr						0xA093
#define	Aid_OneHourAvgPwr				0xA094
#define	Aid_OneDayAvgPwr				0xA095
#define	Aid_OneWeekAvgPwr				0xA096
#define	Aid_MonthAvgPwr					0xA097
#define	Aid_PwrInit						0xA098	
#define	Aid_PsuTemp						0xA099	
#define	Aid_RcuCpuDutyCycle				0xA09A	
#define	Aid_DtuCpuDutyCycle				0xA09B	

#define	Aid_PsuHighTempAlm				0xA09C
#define	Aid_PsuHighTempSdAlm			0xA09D
#define	Aid_PsuRipple_5_6V				0xA09E
#define	Aid_OvAcAlarm					0xA09F
#define Aid_SystemBarCode				0xA0A0


#define	Aid_ROType						0xA0FE
#define	Aid_AlarmFlag					0xA0FF	//add bkn


#define Aid_DetVoltage					0xA100
#define Aid_FwdInPwrOffset_2G			0xA101
#define Aid_FwdInPwrOffset_3G			0xA102
#define Aid_FwdInPwrOffset_WI0			0xA103
#define Aid_FwdInPwrOffset_WI1			0xA104
#define Aid_FwdOptInPwrOffset_2G		0xA105
#define Aid_FwdOptInPwrOffset_3G		0xA106
#define Aid_FwdOptInPwrOffset_WI0		0xA107
#define Aid_FwdOptInPwrOffset_WI1		0xA108
#define Aid_Rvs0OutPwrOffset_2G			0xA109
#define Aid_Rvs1OutPwrOffset_2G			0xA10A
#define Aid_Rvs0OutPwrOffset_3G			0xA10B
#define Aid_Rvs1OutPwrOffset_3G			0xA10C
#define Aid_Rvs0OutPwrOffset_WI			0xA10D
#define Aid_Rvs1OutPwrOffset_WI			0xA10E
#define Aid_PD0PwrOffset				0xA10F
#define Aid_PD1PwrOffset				0xA110
#define Aid_PD2PwrOffset				0xA111
#define Aid_PD3PwrOffset				0xA112
#define Aid_PD4PwrOffset				0xA113
#define Aid_PD5PwrOffset				0xA114
#define Aid_FwdOptInALCLvl_2G			0xA115
#define Aid_FwdOptInALCLvl_3G			0xA116
#define Aid_FwdOptInALCLvl_WI0			0xA117
#define Aid_FwdOptInALCLvl_WI1			0xA118
#define Aid_FwdOptInALCOnOff_2G			0xA119
#define Aid_FwdOptInALCOnOff_3G			0xA11A
#define Aid_FwdOptInALCOnOff_WI0		0xA11B
#define Aid_FwdOptInALCOnOff_WI1		0xA11C
#define	Aid_FwdAttnOffset_2G			0xA11D
#define	Aid_Rvs0AttnOffset_2G			0xA11E
#define	Aid_Rvs1AttnOffset_2G			0xA11F
#define	Aid_FwdAttnOffset_3G			0xA120
#define	Aid_Rvs0AttnOffset_3G			0xA121
#define	Aid_Rvs1AttnOffset_3G			0xA122
#define	Aid_FwdInAttnOffset_WI0			0xA123
#define	Aid_Rvs0AttnOffset_WI			0xA124
#define	Aid_FwdInAttnOffset_WI1			0xA125
#define	Aid_Rvs1AttnOffset_WI			0xA126
#define	Aid_Bip0ErrCnt					0xA127
#define	Aid_Bip1ErrCnt					0xA128
#define	Aid_Bip2ErrCnt					0xA129
#define	Aid_Bip3ErrCnt					0xA12A
#define	Aid_Bip4ErrCnt					0xA12B
#define	Aid_Bip5ErrCnt					0xA12C
#define Aid_RODelay						0xA12D
#define Aid_RHU0DelayOffset				0xA12E
#define Aid_RHU1DelayOffset				0xA12F
#define Aid_RHU2DelayOffset				0xA130
#define Aid_RHU3DelayOffset				0xA131
#define Aid_RHU4DelayOffset				0xA132
#define Aid_RHU5DelayOffset				0xA133
#define Aid_RHU6DelayOffset				0xA134
#define Aid_RHU7DelayOffset				0xA135
#define Aid_RHU8DelayOffset				0xA136
#define Aid_RHU9DelayOffset				0xA137
#define Aid_RHU10DelayOffset			0xA138
#define Aid_RHU11DelayOffset			0xA139
#define Aid_RHU12DelayOffset			0xA13A
#define Aid_RHU13DelayOffset			0xA13B
#define Aid_RHU14DelayOffset			0xA13C
#define Aid_RHU15DelayOffset			0xA13D
#define Aid_RHU16DelayOffset			0xA13E
#define Aid_RHU17DelayOffset			0xA13F
#define Aid_RHU18DelayOffset			0xA140
#define Aid_RHU19DelayOffset			0xA141
#define Aid_RHU20DelayOffset			0xA142
#define Aid_RHU21DelayOffset			0xA143
#define Aid_RHU22DelayOffset			0xA144
#define Aid_RHU23DelayOffset			0xA145
#define Aid_RHU24DelayOffset			0xA146
#define Aid_RHU25DelayOffset			0xA147
#define Aid_RHU26DelayOffset			0xA148
#define Aid_RHU27DelayOffset			0xA149
#define Aid_RHU28DelayOffset			0xA14A
#define Aid_RHU29DelayOffset			0xA14B
#define Aid_RHU30DelayOffset			0xA14C
#define Aid_RHU31DelayOffset			0xA14D
#define	Aid_FwdInAttnTemp_2G			0xA14E
#define	Aid_Rvs0AttnTemp_2G				0xA14F
#define	Aid_Rvs1AttnTemp_2G				0xA150
#define	Aid_FwdInAttnTemp_3G			0xA151
#define	Aid_Rvs0AttnTemp_3G				0xA152
#define	Aid_Rvs1AttnTemp_3G				0xA153
#define	Aid_FwdInAttnTemp_WI0			0xA154
#define	Aid_Rvs0AttnTemp_WI				0xA155
#define	Aid_FwdInAttnTemp_WI1			0xA156
#define	Aid_Rvs1AttnTemp_WI				0xA157
#define	Aid_FwdOutPwrOffset_2G			0xA158
#define	Aid_FwdOutPwrOffset_WI0			0xA15A
#define	Aid_FwdOutPwrOffset_WI1			0xA15B
#define	Aid_OutAttValue					0xA15c
#define	Aid_TotAttOffset				0xA15d
#define	Aid_FwdAttn1_2G					0xA15E
#define	Aid_FwdAttn2_2G					0xA15f
#define	Aid_FwdAttn3_2G					0xA160
#define	Aid_FwdAttn4_2G					0xA161
#define	Aid_RvsAttn1_2G					0xA166
#define	Aid_RvsAttn2_2G					0xA167
#define	Aid_RvsAttn3_2G					0xA168
#define	Aid_RvsAttn4_2G					0xA169
#define	Aid_RmtInstall					0xA16E
#define	Aid_RmtStatus					0xA16F
#define	Aid_IFOnOff_2G					0xA170
#define	Aid_IFOnOff_3G					0xA171
#define Aid_10M_REF_On					0xA172
#define Aid_AGSPLLOnOff					0xA173  
#define	Aid_FwdPLLFreg_2G				0xA174
#define	Aid_RvsPLLFreg_2G				0xA175
#define	Aid_FwdPLLFreg_3G				0xA176
#define	Aid_RvsPLLFreg_3G				0xA177
#define	Aid_AgsPLLFreq					0xA178
#define	Aid_FwdPLLFregOffset_2G			0xA179
#define	Aid_RvsPLLFregOffset_2G			0xA17b
#define	Aid_RvsPLLFregOffset_3G			0xA17c
#define Aid_LNAOnOff_3G					0xA181
#define Aid_LNAOnOff_2G					0xA182
#define	Aid_FwdPLLFregTemp_2G			0xA19F
#define	Aid_FwdPLLFregTemp_3G			0xA1A0
#define	Aid_FwdOverVoltage_2G			0xA1A1
#define	Aid_FwdOverVoltage_3G			0xA1A2
#define	Aid_CWPLLFreq					0xA1A3
#define Aid_UDCOnOff_DUO				0xA1A4
#define Aid_UDCOnOff_WI0				0xA1A5

//#define Aid_UDCOnOff_3G					0xD200
#define Aid_UDCOnOff_WI1				0xD210


#define Aid_FwdInPwrCAL_2G				0xA1AD
#define Aid_FwdInPwrCAL_3G				0xA1AE
#define Aid_FwdInPwrCAL_WI0				0xA1AF
#define Aid_FwdInPwrCAL_WI1				0xA1B0

#define Aid_InAlcAttn_2G				0xA1B1
#define Aid_InAlcAttn_3G				0xA1B2
#define Aid_InAlcAttn_WiBro0			0xA1B3
#define Aid_InAlcAttn_WiBro1			0xA1B4

#define Aid_Rvs0DigitalPwr_2G			0xA1B7
#define Aid_Rvs1DigitalPwr_2G			0xA1B8
#define Aid_Rvs0DigitalPwr_3G			0xA1B9
#define Aid_Rvs1DigitalPwr_3G			0xA1BA
#define Aid_RvsDigitalPwr_WI0			0xA1BB
#define Aid_RvsDigitalPwr_WI1			0xA1BC

#define Aid_Service_Use					0xA1BF

//#define Aid_UDCOnOff_3G					0xA1C1
//#define Aid_UDCOnOff_2G					0xA1C2

#define Aid_LteDet						0xA1C1


#define Aid_FwdInPwrOffset_LT0			0xA1C3
#define Aid_FwdDigiInPwr_LT0			0xA1C5
#define Aid_FwdDigiInPwrOffset_LT0		0xA1C6
#define Aid_FwdDigiInALCLvl_LT0			0xA1C7
#define Aid_FwdDigiInALCOnOff_LT0		0xA1C8

#define Aid_FwdAttOffset_LT0			0xA1CA
#define Aid_FwdAtt1_Lte					0xA1CB


#define Aid_FwdAttOffset_LT1			0xA1CC
#define Aid_RvsOutPwrOffset_Lte0		0xA1CD
#define Aid_RvsOutPwrOffset_Lte1		0xA1CE
#define Aid_RvsAttOffset_Lte0			0xA1CF
#define Aid_RvsAttOffset_Lte1			0xA1D0
#define Aid_RvsDigPwr_LT0				0xA1D1
#define Aid_RvsDigPwr_LT1				0xA1D3

#define Aid_FwdTempCompAtt_Lte0			0xA1DD
#define Aid_FwdTempCompAtt_Lte1			0xA1DE
#define Aid_RvsTempCompAtt_Lte0			0xA1DF
#define Aid_RvsTempCompAtt_Lte1			0xA1E0
#define Aid_FwdUdcOnOff_Lte				0xA1E8


#define Aid_DelayMeasureVal				0xA1F6


#define Aid_FwdInPwrOffset_LT1			0xA1F9
#define Aid_FwdDigiInPwr_LT1			0xA1FA
#define Aid_FwdDigiInPwrOffset_LT1		0xA1FB
#define Aid_FwdDigiInALCLvl_LT1			0xA1FC
#define Aid_FwdDigiInALCOnOff_LT1		0xA1FD

#define	Aid_RhuDet0Voltage				0xA200
#define	Aid_RhuDet1Voltage				0xA201
#define Aid_Rvs0InPwr_2G				0xA202
#define Aid_RmtRvs1OpticInPwr_2G		0xA203
#define Aid_Rvs0InPwr_3G				0xA204
#define Aid_RmtRvs1OpticInPwr_3G		0xA205
#define Aid_Rvs0InPwr_WiBro				0xA206
#define Aid_Rvs1InPwr_WiBro				0xA207

#define Aid_FeedBackPwr_2G				0xA208
#define Aid_FeedBackPwr_3G				0xA209
#define Aid_FeedBackPwr_Wibro0			0xA20A
#define Aid_FeedBackPwr_Wibro1			0xA20B

#define Aid_RmtPilotDet_2G				0xA20C
#define Aid_RmtPilotDet_3G				0xA20D
#define Aid_RmtPilotDet_Wibro0			0xA20E
#define Aid_RmtPilotDet_Wibro1			0xA20F

#define Aid_Rvs0InPwrOffset_2G			0xA210
#define Aid_Rvs1InPwrOffset_2G			0xA211
#define Aid_Rvs0InPwrOffset_3G			0xA212
#define Aid_Rvs1InPwrOffset_3G			0xA213
#define Aid_Rvs0InPwrOffset_WiBro		0xA214
#define Aid_Rvs1InPwrOffset_WI			0xA215
	
#define Aid_FeedBackPwrOffset_2G 		0xA216
#define Aid_FeedBackPwrOffset_3G		0xA217
#define Aid_FeedBackPwrOffset_WiBro		0xA218
#define Aid_FeedBackPwrOffset_WI1		0xA219


#define Aid_RmtPilotDetOffset_2G		0xA21A
#define Aid_RmtPilotDetOffset_3G		0xA21B
#define Aid_RmtPilotDetOffset_WI0		0xA21C
#define Aid_RmtPilotDetOffset_WI1		0xA21D
#define Aid_FwdPwrOffset_2G				0xA21E
#define Aid_FwdPwrOffset_3G				0xA21F

#define Aid_FwdPwrOffset_WiBro0			0xA220
#define Aid_FwdPwrOffset_WiBro1			0xA221

#define Aid_RmtPD0PwrOffset				0xA222
#define Aid_RmtPD1PwrOffset				0xA223
#define Aid_RmtExtPD0PwrOffset			0xA224
#define Aid_RmtExtPD1PwrOffset			0xA225
#define Aid_RmtExtPD2PwrOffset			0xA226

#define Aid_Rvs0SDLvl_2G				0xA22C
#define Aid_Rvs1SDLvl_2G				0xA22D

#define Aid_Rvs0SDLvl_3G				0xA22E
#define Aid_Rvs1SDLvl_3G				0xA22F

#define Aid_Rvs0SDLvl_WiBro0			0xA230
#define Aid_Rvs1SDLvl_WiBro0			0xA231


#define Aid_Rvs0ALCLvl_2G				0xA232
#define Aid_Rvs1ALCLvl_2G				0xA233
#define Aid_Rvs0ALCLvl_3G				0xA234
#define Aid_Rvs1ALCLvl_3G				0xA235
#define Aid_Rvs0ALCLvl_WiBro0			0xA236
#define Aid_Rvs1ALCLvl_WiBro0			0xA237

#define Aid_Rvs0ALCOnOff_2G				0xA238
#define Aid_Rvs1ALCOnOff_2G				0xA239
#define Aid_Rvs0ALCOnOff_3G				0xA23A
#define Aid_Rvs1ALCOnOff_3G				0xA23B
#define Aid_Rvs0InALCOnOff_WiBro		0xA23C
#define Aid_Rvs1InALCOnOff_WiBro		0xA23D	//add bkn

#define Aid_FwdAtt_2G					0xA23E

#define Aid_RmtRvs1ALCOnOff_WiBro0		0xA23D


#define Aid_RmtFeedAttn_2G				0xA23F

#define Aid_RmtRvs0Attn_2G				0xA240
#define Aid_RmtRvs1Attn_2G				0xA241
#define Aid_Aid_FwdAtt_3G				0xA242

#define Aid_RmtFeedAttn_3G				0xA243
#define Aid_RmtRvs0Attn_3G				0xA244
#define Aid_RmtRvs1Attn_3G				0xA245

#define Aid_RmtFeed0Attn_WI				0xA248
#define Aid_RmtFeed1Attn_WI				0xA249
#define Aid_RmtRvsAttn_WiBro			0xA24A
#define Aid_RmtRvs1Attn_WI				0xA24B

#define Aid_RmtFwdAttOffset_2G			0xA24C
#define Aid_RmtFeedAttOffset_2G			0xA24D
#define Aid_RmtRvs0AttOffset_2G			0xA24E
#define Aid_RmtRvs1AttOffset_2G			0xA24F

#define Aid_RmtFwdAttOffset_3G			0xA250
#define Aid_RmtFeedAttOffset_3G			0xA251
#define Aid_RmtRvs0AttOffset_3G			0xA252
#define Aid_RmtRvs1AttOffset_3G			0xA253
#define Aid_RmtFwd0AttOffset_Wibro		0xA254
#define Aid_RmtFwd1AttOffset_Wibro		0xA255
#define Aid_RmtFeed0AttOffset_Wibro		0xA256
#define Aid_RmtFeed1AttOffset_Wibro		0xA257
#define Aid_RmtRvs0AttOffset_Wibro		0xA258
#define Aid_RmtRvs1AttOffset_Wibro		0xA259
#define Aid_OpticSw						0xA25A

#define Aid_RmtDPDOnOff_2G				0xA25B
#define Aid_RmtDPDReset_2G				0xA25C
#define Aid_RmtCOEFOnOff1_2G 			0xA25D
#define Aid_RmtCOEFOnOff2_2G 			0xA25E
#define Aid_RmtDPDLmtEnableLvl_2G		0xA260
#define Aid_RmtAGCEnable_2G 			0xA261
#define Aid_RmtDPDSts_2G 				0xA262

#define Aid_RmtDPDOnOff_3G				0xA263
#define Aid_RmtDPDReset_3G				0xA264
#define Aid_RmtCOEFOnOff1_3G 			0xA265
#define Aid_RmtCOEFOnOff2_3G 			0xA266
#define Aid_RmtDPDLmtEnableLvl_3G		0xA268
#define Aid_RmtAGCEnable_3G 			0xA269
#define Aid_RmtDPDSts_3G 				0xA26A

#define Aid_RmtDPDOnOff_WiBro0			0xA26B
#define Aid_RmtDPDReset_WiBro0			0xA26C
#define Aid_RmtCOEFOnOff1_WiBro0 		0xA26D
#define Aid_RmtCOEFOnOff2_WiBro0 		0xA26E
#define Aid_RmtDPDLmtEnableLvl_WiBro0	0xA270
#define Aid_RmtAGCEnable_WiBro0 		0xA271
#define Aid_RmtDPDSts_WiBro0 			0xA272

#define Aid_RmtDPDOnOff_WiBro1			0xA273
#define Aid_RmtDPDReset_WiBro1			0xA274
#define Aid_RmtCOEFOnOff1_WiBro1 		0xA275
#define Aid_RmtCOEFOnOff2_WiBro1 		0xA276
#define Aid_RmtDPDLmtEnableLvl_WiBro1	0xA278
#define Aid_RmtAGCEnable_WiBro1 		0xA279
#define Aid_RmtDPDSts_WiBro1 			0xA27A

#define Aid_BIPError0Cnt 				0xA27B		
#define Aid_RmtBIPError1Cnt 			0xA27C
#define Aid_ExtBIPError0Cnt 			0xA27D
#define Aid_ExtBIPError1Cnt 			0xA27E
#define Aid_ExtBIPError2Cnt 			0xA27F

#define Aid_RmtULDelayOffset 			0xA285


#define Aid_AMPTemp_2G 					0xA287
#define Aid_AMPTemp_3G 					0xA288
#define Aid_AMPTemp_WiBro 				0xA289


#define Aid_RmtFwdAttTemp_2G			0xA28A
#define Aid_RmtRvs0AttTemp_2G 			0xA28B
#define Aid_RmtRvs1AttTemp_2G 			0xA28C
#define Aid_RmtFwdAttTemp_3G			0xA28D
#define Aid_RmtRvs0AttTemp_3G 			0xA28E
#define Aid_RmtRvs1AttTemp_3G 			0xA28F

#define Aid_RmtFwdAttTemp_Wibro0		0xA290
#define Aid_RmtRvs0AttTemp_Wibro0 		0xA291
#define Aid_RmtFwdAttTemp_Wibro1		0xA292
#define Aid_RmtRvs0AttTemp_Wibro1 		0xA293

#define	Aid_UDC0OnOff_2G				0xA294
#define	Aid_UDC1OnOff_2G				0xA295
#define	Aid_UDC0OnOff_3G				0xA296
#define	Aid_UDC1OnOff_3G				0xA297
#define	Aid_UDC0OnOff_WI				0xA298
#define	Aid_UDC1OnOff_WI				0xA299

#define	Aid_TS2ReturnOnOff				0xA29A

#define	Aid_RmtFwdDelayOffset_2G		0xA29B
#define	Aid_RmtFwdDelayOffset_3G		0xA29C
#define	Aid_RmtFwdDelayOffset_WI0		0xA29D
#define	Aid_RmtFwdDelayOffset_WI1		0xA29E

#define	Aid_RmtRvs0DelayOffset_2G		0xA29F
#define	Aid_RmtRvs1DelayOffset_2G		0xA2A0
#define	Aid_RmtRvs0DelayOffset_3G		0xA2A1
#define	Aid_RmtRvs1DelayOffset_3G		0xA2A2
#define	Aid_RmtRvsDelayOffset_WI0		0xA2A3
#define	Aid_RmtRvsDelayOffset_WI1		0xA2A4

#define	Aid_FwdFPGADelaySet_2G			0xA2A5
#define	Aid_FwdFPGADelaySet_3G			0xA2A6
#define	Aid_FwdFPGADelaySet_Wibro		0xA2A7
#define	Aid_FwdFPGADelaySet_Wibro1		0xA2A8

#define	Aid_RmtRvs0FPGADelaySet_2G		0xA2A9
#define	Aid_RmtRvs1FPGADelaySet_2G		0xA2AA
#define	Aid_Rvs0FPGADelaySet_3G			0xA2AB
#define	Aid_Rvs1FPGADelaySet_3G			0xA2AC
#define	Aid_RvsFPGADelaySet_Wibro		0xA2AD
#define	Aid_Rvs1FPGADelaySet_Wibro1		0xA2AE

#define Aid_ReturnOnOffFlag				0xA2AF


#define	Aid_CWOnOffFlag					0xA2B0
#define	Aid_RmtFwdDigitalPwr_2G			0xA2B1
#define	Aid_RmtFwdDigitalPwr_3G			0xA2B2
#define	Aid_RmtFwdDigitalPwr_WiBro0		0xA2B3
#define	Aid_RmtFwdDigitalPwr_WiBro1		0xA2B4

#define	Aid_CFRTargetLvl_2G				0xA2B5
#define	Aid_CFRTargetLvl_3G				0xA2B6
#define Aid_CFRTargetLvl_WiBro0			0xA2B7
#define Aid_RmtCFRTargetLvl_WI1			0xA2B8

#define Aid_RmtTsyncDelayOffset			0xA2BF

#define Aid_RmtPD2PwrOffset				0xA2C4

#define Aid_FwdAtt_2G					0xA23E
#define Aid_FwdAtt_3G					0xA242


#define Aid_DPDOnOff_Lte18_S				0xA2CC
#define Aid_DPDReset_Lte18_S				0xA2CD
#define Aid_DPDStatus_Lte18_S				0xA2D0

#define Aid_DPDOnOff_Lte18_M				0xA2D1
#define Aid_DPDReset_Lte18_M				0xA2D2
#define Aid_DPDStatus_Lte18_M				0xA2D5

#define Aid_DPDErrStatus_Lte18_S			0xA2D8
#define Aid_DPDErrStatus_Lte18_M			0xA2D9

#define Aid_DigFeedBackPwr_Lte18_S			0xA2DC
#define Aid_DigFeedBackPwr_Lte18_M			0xA2DD


#define Aid_AmpFeedBackTempAtt			0xA2DF
#define Aid_AmpFeedBackPwr				0xA2E0
#define Aid_AmpFeedBackPwrOffset		0xA2E1
#define Aid_AmpFeedBackAtt				0xA2E2
#define Aid_AmpFeedBackAttOffset		0xA2E3


#define Aid_DPDOnOff_Lte21_S			 0xA2E4	
#define Aid_DPDOnOff_Lte21_M			 0xA2E5	
#define Aid_DPDOnOff_Lte26_S			 0xA2E6	
#define Aid_DPDOnOff_Lte26_M			 0xA2E7	

#define Aid_DPDStatus_Lte21_S			 0xA2E8	
#define Aid_DPDStatus_Lte21_M			 0xA2E9	
#define Aid_DPDStatus_Lte26_S			 0xA2EA	
#define Aid_DPDStatus_Lte26_M			 0xA2EB	

#define Aid_DPDErrStatus_Lte21_S		 0xA2EC	
#define Aid_DPDErrStatus_Lte21_M		 0xA2ED	
#define Aid_DPDErrStatus_Lte26_S		 0xA2EE	
#define Aid_DPDErrStatus_Lte26_M		 0xA2EF	

#define Aid_DPDReset_Lte21_S		 	 0xA2F0	
#define Aid_DPDReset_Lte21_M			 0xA2F1	
#define Aid_DPDReset_Lte26_S		 	 0xA2F2	
#define Aid_DPDReset_Lte26_M			 0xA2F3

#define Aid_DigFeedBackPwr_Lte21_S	 	 0xA2F4	
#define Aid_DigFeedBackPwr_Lte21_M	 	 0xA2F5	
#define Aid_DigFeedBackPwr_Lte26_S	 	 0xA2F6	
#define Aid_DigFeedBackPwr_Lte26_M	 	 0xA2F7	

#define Aid_FwdFPGADelaySet_Lte21_S	 	 0xA2F8	
#define Aid_FwdFPGADelaySet_Lte21_M	 	 0xA2F9	
#define Aid_FwdFPGADelaySet_Lte26_20M_S		 0xA2FA	
#define Aid_FwdFPGADelaySet_Lte26_20M_M		 0xA2FB	

#define Aid_Rvs0FPGADelaySet_Lte21_S	 0xA2FC	
#define Aid_Rvs1FPGADelaySet_Lte21_M	 0xA2FD	
#define Aid_Rvs0FPGADelaySet_Lte26_20M_S	 0xA2FE	
#define Aid_Rvs1FPGADelaySet_Lte26_20M_M	 0xA2FF	

#define Aid_LIFRStatus			 		0xA300

#define	Aid_LIFRRvsPLLFreg_2G			0xA301
#define	Aid_LIFRRvsPLLFreg_3G			0xA302
#define	Aid_LIFRRvsPLLFregOffset_2G		0xA303
#define	Aid_LIFRRvsPLLFregOffset_3G		0xA304


#define Aid_RmtRvsPwrOffset_2G			0xA305
#define Aid_RmtRvsPwrOffset_3G			0xA306
#define Aid_RmtFwdRauOutPwrOffset_2G	0xA307
#define Aid_RmtFwdRauOutPwrOffset_3G	0xA308
#define	Aid_RmtROutAttValue				0xA309
#define	Aid_RmtRTotAttOffset			0xA30A

#define	Aid_RmtFwdAttn1_2G				0xA30B
#define	Aid_RmtFwdAttn2_2G				0xA30C
#define	Aid_RmtFwdAttn3_2G				0xA30D
#define	Aid_RmtFwdAttn1_3G				0xA30E
#define	Aid_RmtFwdAttn2_3G				0xA31F
#define	Aid_RmtFwdAttn3_3G				0xA310
#define	Aid_RmtRvsAttn1_2G				0xA311
#define	Aid_RmtRvsAttn2_2G				0xA312
#define	Aid_RmtRvsAttn3_2G				0xA313
#define	Aid_RmtRvsAttn1_3G				0xA314
#define	Aid_RmtRvsAttn2_3G				0xA315
#define	Aid_RmtRvsAttn3_3G				0xA316

#define	Aid_RmtRefAttn					0xA317
#define	Aid_TxEquVal_2G					0xA318
#define	Aid_TxEquVal_3G					0xA319
#define	Aid_RxEquVal_2G					0xA31A
#define	Aid_RxEquVal_3G					0xA31B
#define	Aid_RmtRvsLNAOnOff_2G			0xA181
#define	Aid_RmtRvsLNAOnOff_3G			0xA182

#define	Aid_LIFRFWD_EQ_A_2G				0xA305
#define	Aid_LIFRFWD_EQ_B1_2G			0xA306
#define	Aid_LIFRFWD_EQ_B2_2G			0xA307
#define	Aid_LIFRRvs_EQ_A_2G				0xA308
#define	Aid_LIFRRvs_EQ_B1_2G			0xA309
#define	Aid_LIFRRvs_EQ_B2_2G			0xA30a
#define	Aid_LIFRFWD_EQ_A_3G				0xA30b
#define	Aid_LIFRFWD_EQ_B1_3G			0xA30c
#define	Aid_LIFRFWD_EQ_B2_3G			0xA30d
#define	Aid_LIFRRvs_EQ_A_3G				0xA30e
#define	Aid_LIFRRvs_EQ_B1_3G			0xA30f
#define	Aid_LIFRRvs_EQ_B2_3G			0xA310

#define	Aid_LIFRvs_FR_A_2G				0xA311
#define	Aid_LIFRvs_FR_B1_2G				0xA312
#define	Aid_LIFRvs_FR_B2_2G				0xA313
#define	Aid_LIFRvs_FR_A_3G				0xA314
#define	Aid_LIFRvs_FR_B1_3G				0xA315
#define	Aid_LIFRvs_FR_B2_3G				0xA316
#define	Aid_LIFRvs_FR2_A_3G				0xA317
#define	Aid_LIFRefAttOnOff				0xA318

#define	Aid_LIFAgsPwr					0xA345

#define	Aid_RmtAGSPwr					0xA346

#define	Aid_Rvs0OutPwr_Lte				0xA3AD
#define	Aid_Rvs1OutPwr_Lte				0xA3AE
#define	Aid_Rvs0OutPwrOffset_Lte		0xA3B1
#define	Aid_Rvs1OutPwrOffset_Lte		0xA3B2
#define	Aid_Rvs0Att_Lte					0xA3C5
#define	Aid_Rvs1Att_Lte					0xA3C6
#define	Aid_FwdOffsetAtt_Lte			0xA3C7
#define	Aid_Rvs0OffsetAtt_Lte			0xA3C8
#define	Aid_Rvs1OffsetAtt_Lte			0xA3C9
#define Aid_UDCOnOff_Lte				0xA3CA
#define Aid_FwdTempCompAtt_Lte			0xA3CC
#define Aid_Rvs0TempCompAtt_Lte			0xA3CD
#define Aid_Rvs1TempCompAtt_Lte			0xA3CE
#define Aid_ExtFwdTempCompAtt_Lte		0xA3CF

#define Aid_FwdDigitalPwr_Lte			0xA3D1
#define Aid_FwdDigitalPwr_2G			0xA3D2


#define Aid_FwdOutPwrOffset_LT0			0xA3D3
#define Aid_RmtFwdDelayOffset_LT0			0xA3D5
#define Aid_RmtRvsDelayOffset_LT0			0xA3D6
#define Aid_RmtRvsDelayOffset_LT1			0xA3D7
#define Aid_RmtFwdFPGADelaySet_LT0			0xA3D8
#define Aid_RmtRvs0FPGADelaySet_Lte			0xA3D9
#define Aid_RmtRvs1FPGADelaySet_Lte			0xA3DA
#define Aid_RmtExtFwdOffsetAtt_Lte			0xA3DC

#define Aid_AMPTemp_LT					0xA3E2
#define Aid_CFRTargetLvl_LT0			0xA3E3
#define Aid_CFRTargetLvl_LT1			0xA3E4

#define Aid_FwdOutPwrOffset_LT1			0xA3E5
#define Aid_FwdDelayOffset_LT1			0xA3E6
#define Aid_RmtFwdDigitalPwr_LT1		0xA3E7
#define Aid_RmtFwdFPGADelaySet_LT1		0xA3E8
#define Aid_RmtLTE_CDMA_SumOnOff		0xA3E9
#define Aid_ODU_CommType				0xA3EA
#define Aid_BroadCastPeriod				0xA3EB
//[A] 2013-10-17 BKN
//bkn - add. 131014
#define Aid_RmtFwdFPGADelaySet_3G			0xA3F0
#define Aid_RmtRvs0FPGADelaySet_3G			0xA3F1
#define Aid_RmtRvs1FPGADelaySet_3G			0xA3F2
//[E]
#define Aid_DigOptRptDelayOffset_Lte	0xA3F6
#define Aid_DigOptRptDelayOffset_3G  	0xA3F7
#define Aid_DigOptRptDelayOffset_WI0	0xA3F8
#define Aid_DigOptRptDelayOffset_WI1	0xA3F9



#define Aid_Rau_RvsOutPwrDet_2G				0xA400
#define Aid_Rau_RvsOutPwrDet_3G				0xA402

#define Aid_Rau_RvsInPwr_2G					0xA406
#define Aid_Rau_RvsLnaOutPwr_2G				0xA407
	
#define Aid_Rau_RvsInPwr_3G					0xA408
#define Aid_Rau_RvsLnaOutPwr_3G				0xA409


#define Aid_Rau_FwdOutPwrOffset_2G			0xA40C
#define Aid_Rau_RvsInPwrOffset_2G			0xA40D
#define Aid_Rau_RvsLnaOutPwrOffset_2G		0xA40E

#define Aid_Rau_FwdOutPwrOffset_3G			0xA40F
#define Aid_Rau_RvsInPwrOffset_3G			0xA410
#define Aid_Rau_RvsLnaOutPwrOffset_3G		0xA411

#define Aid_Rau_RvsSDLvl_2G					0xA415
#define Aid_Rau_RvsSDLvl_3G					0xA416

#define Aid_Rau_MprPilotOnOff_2G			0xA418
#define Aid_Rau_MprPilotOnOff_3G			0xA419

#define Aid_Rau_CableCompAtt_2G				0xA41B
#define Aid_Rau_CableCompAtt_3G				0xA41C	


#define Aid_Rau_RvsCableCompAtt_2G			0xD078
#define Aid_Rau_RvsCableCompAtt_3G			0xD079


#define Aid_Rau_FwdOutOffsetAtt_2G			0xA41E
#define Aid_Rau_CableCompOffsetAtt_2G		0xA41F

#define Aid_Rau_FwdOutOffsetAtt_3G			0xA420
#define Aid_Rau_CableCompOffsetAtt_3G		0xA421

#define Aid_Rau_RoCablePwr_2G				0xA424
#define Aid_Rau_RoCablePwr_3G				0xA425



#define 	Aid_OptReset						0xA500
#define 	Aid_Opt0Alarm					0xA501
#define 	Aid_LD0Type						0xA502
#define 	Aid_Opt1Alarm					0xA503
#define 	Aid_LD1Type						0xA504
#define 	Aid_Opt2Alarm					0xA505
#define 	Aid_LD2Type						0xA506
#define 	Aid_Opt3Alarm					0xA507
#define 	Aid_LD3Type						0xA508
#define 	Aid_Opt4Alarm					0xA509
#define 	Aid_LD4Type						0xA50A
#define 	Aid_Opt5Alarm					0xA50B
#define 	Aid_LD5Type						0xA50C
#define 	Aid_ExtOpt0Alarm					0xA50D
#define 	Aid_ExtLD0Type					0xA50E	
#define 	Aid_ExtOpt1Alarm					0xA50F
#define 	Aid_ExtLD1Type					0xA510
#define 	Aid_ExtOpt2Alarm					0xA511
#define 	Aid_ExtLD2Type					0xA512
#define 	Aid_SFP0Temp					0xA51F
#define 	Aid_SFP1Temp					0xA520
#define 	Aid_Opt6Alarm					0xA521
#define 	Aid_Opt7Alarm					0xA523
#define 	Aid_BIPError1						0xA524
#define 	Aid_Opt8Alarm					0xA525
#define 	Aid_Opt9Alarm					0xA527
#define 	Aid_RDI1							0xA528
#define 	Aid_Bip0SumCnt					0xA52A
#define 	Aid_Bip1SumCnt					0xA52B
#define 	Aid_Bip2SumCnt					0xA52C
#define 	Aid_Bip3SumCnt					0xA52D
#define 	Aid_Bip4SumCnt					0xA52E
#define 	Aid_Bip5SumCnt					0xA52F
#define 	Aid_Bip6SumCnt					0xA530
#define 	Aid_Bip7SumCnt					0xA531
#define 	Aid_Bip8SumCnt					0xA532
#define 	Aid_ExtBip0SumCnt				0xA533
#define 	Aid_ExtBip1SumCnt				0xA534

#define 	Aid_Opt0Alarm_5G				0xA535
#define 	Aid_Opt1Alarm_5G				0xA536
#define 	Aid_Opt2Alarm_5G				0xA537
#define 	Aid_Opt3Alarm_5G				0xA538

#define 	Aid_Opt10Alarm_ODU				0xA539
#define 	Aid_Opt11Alarm_ODU				0xA53A
#define 	Aid_Opt12Alarm_ODU				0xA53B
#define 	Aid_Opt13Alarm_ODU				0xA53C
#define 	Aid_PLLAlarm_FpgaCore			0xA53D
#define 	Aid_PLLAlarm_2G					0xA53E
#define 	Aid_PLLAlarm_3G					0xA53F
#define 	Aid_PLLAlarm_WiBro				0xA540
#define 	Aid_ADAlarm_AD9788				0xA541
#define 	Aid_ADAlarm_AD9777				0xA542
#define 	Aid_DigitalCpuFail				0xA543
#define 	Aid_ODUCpuFail					0xA544
#define 	Aid_SerdesAlarm					0xA545


#define 	Aid_SfpTemp_5G					0xA546
#define 	Aid_SfpTemp_3G					0xA547
#define 	Aid_SfpVcc_5G					0xA548
#define 	Aid_SfpVcc_3G					0xA549
#define 	Aid_SfpTxBias_5G				0xA54A
#define 	Aid_SfpTxBias_3G				0xA54B
#define 	Aid_SfpTxPwr_5G					0xA54C
#define 	Aid_SfpTxPwr_3G					0xA54D
#define 	Aid_SfpAlarmFlag_5G				0xA54E
#define 	Aid_SfpAlarmFlag_3G				0xA54F
#define 	Aid_SfpWarningFlag_5G			0xA550
#define 	Aid_SfpWarningFlag_3G			0xA551

#define 	Aid_SectorCtrl					0xA552
#define 	Aid_SectorSts					0xA553

#define 	Aid_SfpTemp_3G_ODU				0xA554
#define 	Aid_SfpVcc_3G_ODU				0xA555
#define 	Aid_SfpTxBias_3G_ODU			0xA556
#define 	Aid_SfpTxPwr_3G_ODU				0xA557
#define 	Aid_SfpAlarmFlag_3G_ODU			0xA558
#define 	Aid_SfpWarningFlag_3G_ODU		0xA559

#define 	Aid_LinkRptType					0xA55A
#define 	Aid_LinkRptDetMode				0xA55B
#define 	Aid_MhsRefSignal_10Mhz			0xA55C

#define 	Aid_Bip9SumCnt					0xA55D

#define 	Aid_Bip0SumCnt_5G				0xA55E
#define 	Aid_Bip1SumCnt_5G				0xA55F
#define 	Aid_Bip2SumCnt_5G				0xA560
#define 	Aid_Bip3SumCnt_5G				0xA561

#define 	Aid_Bip10SumCnt					0xA562
#define 	Aid_Bip11SumCnt					0xA563
#define 	Aid_Bip12SumCnt					0xA564
#define 	Aid_Bip13SumCnt					0xA565

#define 	Aid_TempOdu						0xA566
#define 	Aid_TempAttnOdu					0xA567


#define Aid_DigLock_Pll10M				 	0xA569	
#define Aid_DigLock_AD9516				 	0xA56A	
#define Aid_DigLock_FpgaDcmCore				0xA56B	
#define Aid_DigLock_Hmc1063					0xA56C	

#define 	Aid_ExtBip2SumCnt				0xA576

#define Aid_ExtPD0PwrLowerAlm			0xA531
	
#define Aid_TreeInstall					0xA601
#define Aid_RauStatus					0xA602

#define Aid_RauInstall					0xA604


#define Aid_RoInstallCnt				0xA615

#define Aid_WiBroSisoUse_Sec1			0xA616		//2014-01-14
#define Aid_WiBroMimoUse_Sec1			0xA617		//2014-01-14
#define Aid_WiBroSisoUse_Sec2			0xA618		//2014-01-14
#define Aid_WiBroMimoUse_Sec2			0xA619		//2014-01-14


#define	Aid_ModuleTptlOnOff				0xAA02




	
#define	Aid_Rvs0InPwr_Lte1 				0xA802		
#define	Aid_Rvs0InPwr_Lte0A1 			0xA803	
#define	Aid_Rvs0InPwr_Lte0A2 			0xA804		
#define	Aid_Rvs0InPwr_Lte1A1 			0xA805		
#define	Aid_Rvs0InPwr_Lte1A2 			0xA806		
#define	Aid_Rvs0InPwr_Ext3G 			0xA807	

#define	Aid_Rvs0FeedBackPwr_Lte1		0xA808
#define	Aid_Rvs0FeedBackPwr_Lte0A1		0xA809
#define	Aid_Rvs0FeedBackPwr_Lte0A2		0xA80A
#define	Aid_Rvs0FeedBackPwr_Lte1A1		0xA80B
#define	Aid_Rvs0FeedBackPwr_Lte1A2		0xA80C
#define	Aid_Rvs0FeedBackPwr_Ext3G		0xA80D




#define Aid_Rvs0InPwrOffset_Lte1		 0xA810
#define Aid_Rvs0InPwrOffset_Lte0A1		 0xA811
#define Aid_Rvs0InPwrOffset_Lte0A2	 	 0xA812
#define Aid_Rvs0InPwrOffset_Lte1A1		 0xA813
#define Aid_Rvs0InPwrOffset_Lte1A2		 0xA814
#define Aid_Rvs0InPwrOffset_Ext3G 		 0xA815

#define Aid_Rvs0FeedBackPwrOffset_Lte1		 0xA816
#define Aid_Rvs0FeedBackPwrOffset_Lte0A1	 0xA817
#define Aid_Rvs0FeedBackPwrOffset_Lte0A2	 0xA818
#define Aid_Rvs0FeedBackPwrOffset_Lte1A1	 0xA819
#define Aid_Rvs0FeedBackPwrOffset_Lte1A2	 0xA81A
#define Aid_Rvs0FeedBackPwrOffset_Ext3G	 	0xA81B

#define Aid_FwdPwrOffset_Lte1			 0xA81E
#define Aid_FwdPwrOffset_Lte0A			 0xA81F
#define Aid_FwdPwrOffset_Lte1A			 0xA820
#define Aid_FwdPwrOffset_Ext3G			 0xA821

#define Aid_Rvs0SDLvl_Lte1				 0xA82C
#define Aid_Rvs0SDLvl_Lte0A1 			 0xA82D
#define Aid_Rvs0SDLvl_Lte0A2 			 0xA82E
#define Aid_Rvs0SDLvl_Lte1A1 			 0xA82F
#define Aid_Rvs0SDLvl_Lte1A2 			 0xA830
#define Aid_Rvs0SDLvl_Ext3G				 0xA831

#define Aid_Rvs0InALCLvl_Lte1			 0xA832
#define Aid_Rvs0InALCLvl_Lte0A1			 0xA833
#define Aid_Rvs0InALCLvl_Lte0A2			 0xA834
#define Aid_Rvs0InALCLvl_Lte1A1			 0xA835
#define Aid_Rvs0InALCLvl_Lte1A2			 0xA836
#define Aid_Rvs0InALCLvl_Ext3G			 0xA837

#define Aid_Rvs0InALCOnOff_Lte1			 0xA838
#define Aid_Rvs0InALCOnOff_Lte0A1		 0xA839
#define Aid_Rvs0InALCOnOff_Lte0A2		 0xA83A
#define Aid_Rvs0InALCOnOff_Lte1A1		 0xA83B
#define Aid_Rvs0InALCOnOff_Lte1A2		 0xA83C
#define Aid_Rvs0InALCOnOff_Ext3G 		 0xA83D

#define Aid_Rvs0Attn_Lte1				 0xA83F
#define Aid_Rvs0Attn_Lte0A1				 0xA841
#define Aid_Rvs0Attn_Lte0A2				 0xA842
#define Aid_Rvs0Attn_Lte1A1				 0xA844
#define Aid_Rvs0Attn_Lte1A2				 0xA845
//#define Aid_Rvs0Attn_Ext3G				 0xA847

#define Aid_FwdOffsetAttn_Lte1			 0xA84C
#define Aid_Rvs0OffsetAttn_Lte1			 0xA84D
#define Aid_FwdOffsetAttn_Lte0A			 0xA84F
#define Aid_Rvs0OffsetAttn_Lte0A1		 0xA851
#define Aid_Rvs0OffsetAttn_Lte0A2		 0xA852
#define Aid_FwdOffsetAttn_Lte1A			 0xA853
#define Aid_Rvs0OffsetAttn_Lte1A1		 0xA854
#define Aid_Rvs0OffsetAttn_Lte1A2		 0xA855
#define Aid_FwdOffsetAttn_Ext3G			 0xA856
#define Aid_Rvs0OffsetAttn_Ext3G 		 0xA857



#define Aid_FwdTempCompAttn_Lte1 		 0xA88B
#define Aid_Rvs0TempCompAttn_Lte1		 0xA88C

#define Aid_FwdTempCompAttn_Lte0A		 0xA88D
#define Aid_Rvs0TempCompAttn_Lte0A1	 	0xA88E
#define Aid_Rvs0TempCompAttn_Lte0A2	 	0xA88F

#define Aid_FwdTempCompAttn_Lte1A		 0xA890
#define Aid_Rvs0TempCompAttn_Lte1A1	 	0xA891
#define Aid_Rvs0TempCompAttn_Lte1A2	 	0xA892

#define Aid_FwdTempCompAttn_Ext3G		 0xA893
#define Aid_Rvs0TempCompAttn_Ext3G		 0xA894

#define Aid_UDC0OnOff_Lte1				 0xA895
#define Aid_UDC0OnOff_Lte0A				 0xA896
#define Aid_UDC0OnOff_Lte1A				 0xA897
#define Aid_UDC0OnOff_Ext3G				 0xA898




#define Aid_MhsFwd0InPwrOffset			 0xAB00
#define Aid_MhsFwd1InPwrOffset			 0xAB01
#define Aid_MhsRvs0OutPwrOffset			 0xAB02
#define Aid_MhsRvs1OutPwrOffset			 0xAB03
#define Aid_MhsFwdDOptInAlcLvl			 0xAB04
#define Aid_MhsFwdDOptInAlcOnOff		 0xAB05
#define Aid_FwdDigInPwr					 0xAB06
#define Aid_MhsRvs0DOptOutPwr			 0xAB07
#define Aid_MhsRvs1DOptOutPwr			 0xAB08
#define Aid_MhsFwd0InPwrOffsetAtt		 0xAB09
#define Aid_MhsFwd1InPwrOffsetAtt		 0xAB0A
#define Aid_MhsRvs0OutPwrOffsetAtt		 0xAB0B
#define Aid_MhsRvs1OutPwrOffsetAtt		 0xAB0C
#define Aid_MhsFwd0InPwrTempAtt			 0xAB0D
#define Aid_MhsFwd1InPwrTempAtt			 0xAB0F
#define Aid_MhsRvs0OutPwrTempAtt		 0xAB10
#define Aid_MhsRvs1OutPwrTempAtt		 0xAB11
#define Aid_Bip6ErrCnt					 0xAB12
#define Aid_Bip7ErrCnt					 0xAB13
#define Aid_Bip8ErrCnt					 0xAB14
#define Aid_Rvs0PwrVolt					 0xAB15
#define Aid_EmhsMhsShsHubSumAlarm		 0xAB17
#define Aid_TreeSts					 	 0xAB18			// MiBOS QRO 사용.
#define Aid_FwdDOptPeakInPwr			 0xAB19

#define Aid_Fwd0DelayOffsetRfu			 0xAB20
#define Aid_Fwd1DelayOffsetRfu			 0xAB21
#define Aid_FwdDelayOffsetDig 			 0xAB22
#define Aid_Rvs0DelayOffsetRfu			 0xAB23
#define Aid_Rvs1DelayOffsetRfu			 0xAB24
#define Aid_Rvs0DelayOffsetDig			 0xAB25
#define Aid_Rvs1DelayOffsetDig			 0xAB28






#define Aid_CdmaFAPwr					 0xAB27
#define Aid_Lte1CfrOnOff				 0xAB2A
#define Aid_UPNODE_DELAY				 0xAB29
#define Aid_UpNodeCascaDelay			 0xAB36
#define Aid_FwdDOptPeakAvgGap			 0xAB3B
#define Aid_SystemDateInformation		 0xAB3C
#define Aid_Bip9ErrCnt					 0xAB3D



#define Aid_Bip10ErrCnt					 0xAB42
#define Aid_Bip11ErrCnt					 0xAB43
#define Aid_Bip12ErrCnt					 0xAB44
#define Aid_Bip13ErrCnt					 0xAB45
#define Aid_CFROnOff_Lte				 0xAB46
#define Aid_CFRTargetLvl_Lte			 0xAB47
//#define Aid_TreeSts						 0xAB48
#define Aid_InstallSts					 0xAB49

#define Aid_MhsDelay				 	 0xAB4A


#define Aid_DDRCwOnOffSts			 	 0xAB50
#define Aid_AddOnTreeSts				 0xAB51		

#define Aid_AddOnInstallInformation	 	 0xAB53

#define Aid_CFROnOff					 0xAB58
#define Aid_CFRTargetLvl				 0xAB59

#define Aid_RvsATT_BR_3G				 0xA568

#define Aid_DelayMeasureBr				 0xAB5C


//[a] 20130819 sjpark
#define	Aid_Bip0ErrCnt_5G					0xAB3E
#define	Aid_Bip1ErrCnt_5G					0xAB3F
#define	Aid_Bip2ErrCnt_5G					0xAB40
#define	Aid_Bip3ErrCnt_5G					0xAB41

#define	Aid_Fwd0DigInPwr					0xAB96
#define	Aid_Fwd1DigInPwr					0xAB97

#define	Aid_iRoInstallInformation			0xAB9A
#define	Aid_iEmhsMhsShsHubSumAlarm			0xAB9B
#define	Aid_iTreeSts						0xAB9C

#define	Aid_DelayOffsetiMhs					0xABA5
#define	Aid_CasCadeDelayiMhs				0xABA6
#define	Aid_CasCadeDelayiRo					0xABA7



#define Aid_Rvs0InPwr					 0xAC00
#define Aid_Rvs0InPwrOffset				 0xAC01
#define Aid_Rvs0InALCLvl				 0xAC02
#define Aid_Rvs0InALCOnOff				 0xAC03
#define Aid_Rvs0SDLvl					 0xAC04
#define Aid_Rvs0Attn					 0xAC05
#define Aid_Rvs0OffsetAttn				 0xAC06
#define Aid_Rvs0DtuTempAttn				 0xAC07


#define Aid_Rvs1InPwr					 0xAC08
#define Aid_Rvs1InPwrOffset				 0xAC09
#define Aid_Rvs1InALCLvl				 0xAC0A
#define Aid_Rvs1InALCOnOff				 0xAC0B
#define Aid_Rvs1SDLvl					 0xAC0C
#define Aid_Rvs1Attn					 0xAC0D
#define Aid_Rvs1OffsetAttn				 0xAC0E
#define Aid_Rvs1TempAttn				 0xAC0F

#define Aid_FwdDigPwr					0xAC10
#define Aid_FwdPwrOffset				0xAC11
#define Aid_FwdOffsetAttn				0xAC12
#define Aid_FwdDtuTempAttn				0xAC13
#define Aid_RoLinkSts					0xAC14

#define Aid_FwdFPGADelaySet_Lte08_S			 0xAC15
#define Aid_FwdFPGADelaySet_Lte08_M			 0xAC16
#define Aid_FwdFPGADelaySet_Lte18_S			 0xAC19
#define Aid_FwdFPGADelaySet_Lte18_M			 0xAC1A
#define Aid_RvsFPGADelaySet_Lte08_S			 0xAC1B
#define Aid_RvsFPGADelaySet_Lte08_M			 0xAC1C
#define Aid_RvsFPGADelaySet_Lte18_S			 0xAC1F
#define Aid_RvsFPGADelaySet_Lte18_M			 0xAC20

#ifdef NEVER
#define Aid_Fwd0FPGADelaySet_Lte0 	 	0xAC15
#define Aid_Fwd1FPGADelaySet_Lte1 	 	0xAC16
#define Aid_Fwd0FPGADelaySet_Lte0A1	 	0xAC17
#define Aid_Fwd1FPGADelaySet_Lte1A1	 	0xAC18
#define Aid_Fwd0FPGADelaySet_Lte0A2	 	0xAC19
#define Aid_Fwd1FPGADelaySet_Lte1A2	 	0xAC1A

#define Aid_Rvs0FPGADelaySet_Lte0 	 	0xAC1B
#define Aid_Rvs1FPGADelaySet_Lte1 	 	0xAC1C
#define Aid_Rvs0FPGADelaySet_Lte0A1	 	0xAC1D
#define Aid_Rvs1FPGADelaySet_Lte1A1	 	0xAC1E
#define Aid_Rvs0FPGADelaySet_Lte0A2	 	0xAC1F
#define Aid_Rvs1FPGADelaySet_Lte1A2	 	0xAC20
#endif /* NEVER */

#define Aid_CFRTargetLvl_2G_Lte 		 0xAC21
#define Aid_CfrTargetLvl_Lte0A			 0xAC22
#define Aid_CfrTargetLvl_Lte1A			 0xAC23


#define Aid_AMPTemp_Lte1 				 0xAC24
#define Aid_AMPTemp_Lte0A				 0xAC25
#define Aid_AMPTemp_Lte1A				 0xAC26
#define Aid_AMPTemp_Ext3G				 0xAC27

#define Aid_CfrOnOff_2G_Lte0			 0xAC2C
#define Aid_CfrOnOff_Lte0A				 0xAC2D
#define Aid_CfrOnOff_Lte1A				 0xAC2E

#define Aid_LowerRoSts					 0xAC2F
#define Aid_TsOffsetAutoCompOnOff		 0xAC30


#define Aid_AmpStsTx0PllFreq 			0xAC31	
#define Aid_AmpStsRx0PllFreq 			0xAC32
#define Aid_AmpStsRx1PllFreq 			0xAC33

#define Aid_AmpStsTx0TplAttn 				0xAC34	
#define Aid_Rvs0AlcAttn					0xAC35		
#define Aid_Rvs1AlcAttn					0xAC36		
#define Aid_AmpStsRetrunLoss 				0xAC37	
#define Aid_AmpStsRx0DetVolt				0xAC38		
#define Aid_AmpStsRx1DetVolt				0xAC39	
#define Aid_AmpThresholdOverTempLmt			0xAC3A		
#define Aid_AmpThresholdOverTempRecovery 	0xAC3B		
#define Aid_AmpThresholdOverPwrLmt			0xAC3C		
#define Aid_AmpThresholdReturnLossLmt		0xAC3D		
#define Aid_AmpThresholdReturnLossRecovery	0xAC3E		
#define Aid_AmpApdStsApdMode 				0xAC3F		
#define Aid_AmpApdSts						0xAC40		
#define Aid_AmpApdStsApdError				0xAC41		
#define Aid_AmpApdStsRfInLvl 				0xAC42		
#define Aid_AmpApdStsRfFeedBackLvl			0xAC43		
#define Aid_AmpApdStsApdWarning				0xAC44		

#define Aid_AmpFwdDelayOffset				0xAC45		
#define Aid_DigFwdDelayOffset				0xAC46	
#define Aid_AmpRvs0DelayOffset				0xAC47		
#define Aid_AmpRvs1DelayOffset				0xAC48		
#define Aid_DigRvs0DelayOffset				0xAC49		
#define Aid_DigRvs1DelayOffset				0xAC4A		

 #define Aid_Rvs0OutPwr 			 		0xAC4B 	 
 #define Aid_Rvs0OutPwrOffset 			 	0xAC4C 	 
 #define Aid_Rvs1OutPwr 			 		0xAC4D 	 
 #define Aid_Rvs1OutPwrOffset 			 	0xAC4E 	 
 #define Aid_Rvs0DigInPwr 				 	0xAC4F 	 
 #define Aid_Rvs1DigInPwr			 		0xAC50	  

#define Aid_ExtFanUse					 	0xAC51   

#define Aid_ApdOutStatus					0xAC52
#define Aid_ApdOutMode						0xAC53
 
#define Aid_RemoteType						0xAC54
#define Aid_OduCpldVersion					0xAC55

#define Aid_AutoMeasurePim2nd				0xAC57

#define Aid_MimoSleepModeOnOff				0xAC57
#define Aid_MimoSleepModeOffTime			0xAC58
#define Aid_MimoSleepModeOnTime				0xAC59

#define Aid_MimoStandbyModeSts				0xAC6B		





#define Aid_Rvs0DigitalPwr_Lte				0xAC5A
#define Aid_Rvs1DigitalPwr_Lte				0xAC5B
#define Aid_FwdDigitalPwr_3G				0xAC5C



#define Aid_FwdFPGADelaySet_3G_Sector2		0xAC5D
#define Aid_Rvs0FPGADelaySet_3G_Sector2		0xAC5E
#define Aid_Rvs1FPGADelaySet_3G_Sector2		0xAC5F

#define Aid_FwdFPGADelaySet_3G_UDC			0xAC60
#define Aid_Rvs0FPGADelaySet_3G_UDC			0xAC61
#define Aid_Rvs1FPGADelaySet_3G_UDC			0xAC62

#define Aid_FwdFPGADelaySet_Lte_UDC			0xAC63
#define Aid_Rvs0FPGADelaySet_Lte_UDC		0xAC64
#define Aid_Rvs1FPGADelaySet_Lte_UDC		0xAC65

#define Aid_CFROnOff_2G						0xAC66	

#define Aid_FwdOffsetAttn_ODU				0xAC67

#define Aid_FwdDigRoHubDelayOffset			0xAC68
#define Aid_Rvs0DigRoHubDelayOffset			0xAC69
#define Aid_Rvs1DigRoHubDelayOffset			0xAC6A

#define Aid_FwdDigRoHubDdrDelayOffset		0xAC6C
#define Aid_Rvs0DigRoHubDdrDelayOffset		0xAC6D
#define Aid_Rvs1DigRoHubDdrDelayOffset		0xAC6E

#define Aid_FwdDigRoHubDaDelayOffset		0xAC6F
#define Aid_Rvs0DigRoHubDaDelayOffset		0xAC70
#define Aid_Rvs1DigRoHubDaDelayOffset		0xAC71

#define Aid_FwdDigRoHubQroDelayOffset		0xAC72
#define Aid_Rvs0DigRoHubQroDelayOffset		0xAC73
#define Aid_Rvs1DigRoHubQroDelayOffset		0xAC74

#define Aid_FwdDigHubDelayOffset			0xAC75
#define Aid_Rvs0DigHubDelayOffset			0xAC76
#define Aid_Rvs1DigHubDelayOffset			0xAC77

#define Aid_Rvs0DigOutPwr					0xAC78
#define Aid_Rvs1DigOutPwr					0xAC79


#define Aid_Rvs0FPGADelaySet_Wibro0_Sector2		0xAC7A
#define Aid_Rvs1FPGADelaySet_Wibro1_Sector2		0xAC7B
#define Aid_FwdFPGADelaySet_3G_Sector3			0xAC7C
#define Aid_Rvs0FPGADelaySet_3G_Sector3			0xAC7D
#define Aid_Rvs1FPGADelaySet_3G_Sector3			0xAC7E
#define Aid_Fwd0FPGADelaySet_Wibro0_Sector2		0xAC7F
#define Aid_Fwd1FPGADelaySet_Wibro1_Sector2		0xAC80

#define Aid_RmtDelayOffset_MPR					0xAC81
#define Aid_RmtDelayOffset_DDR					0xAC82
#define Aid_RmtDelayOffset_DA					0xAC83

#define	Aid_CW0Freq_3G_Hidden				 	0xAC84
#define	Aid_CW0Freq_2G_Hidden					0xAC85
#define	Aid_CW0Freq_WiBro0_Hidden				0xAC86
#define	Aid_CW0Freq_3G_Sector2_Hidden			0xAC87
#define	Aid_CW0Freq_3G_Sector3_Hidden			0xAC88
#define	Aid_CW0Freq_2G_Sector2_Hidden			0xAC8A
#define	Aid_CW0Freq_WiBro0_Sector2_Hidden		0xAC8B			


#define Aid_ApdVersion_Hidden					0xAC8C
#define Aid_AmpSerial_Hidden					0xAC8D	

#define Aid_Lte08FwdPathSel_Dtu					0xAC8E
#define Aid_Lte18FwdPathSel_Dtu					0xAC8F


#define Aid_CFROnOff_WLte21_S					0xAC90			
#define Aid_CFROnOff_WLte21_M					0xAC91			
#define Aid_CFROnOff_Lte26_S					0xAC92			
#define Aid_CFROnOff_Lte26_M					0xAC93			

#define Aid_CFRThreshold_WLte21_S		 		0xAC94			
#define Aid_CFRThreshold_WLte21_M				0xAC95			
#define Aid_CFRThreshold_Lte26_S		 		0xAC96			
#define Aid_CFRThreshold_Lte26_M		 		0xAC97			
#define Aid_AddOnRoLinkSts						0xAC98
#define Aid_AmpFeedBackPllFreq		 			0xAC99			
#define Aid_DpdCoreReset			 			0xAC9A			

#define Aid_AmpFwdOffsetAttn			 		0xAC9B			
#define Aid_AmpAttPairOnOff			 			0xAC9C			
#define Aid_BatteryChargeOnOff			 		0xAC9D			

#define Aid_FwdDigPwr_DPD				 		0xAC9E			
#define Aid_FeedBackPwr_DPD				 		0xAC9F			
#define Aid_Counter_DPD					 		0xACA0			
#define Aid_Counter_DPDReset			 		0xACA1			

#define Aid_DtuPayLoadOff						0xACA2
	

#define Aid_DelayMeasureRo						0xACB0
#define Aid_AroRingConnect						0xACB1
#define Aid_LoopBackTest						0xACB2
#define Aid_LoopBackErrCnt						0xACB3
#define Aid_iRoLinkSts							0xACB4
#define Aid_RoLinkInform_iRo					0xACB5
#define Aid_DPDOnOff_Lte08_S					0xACB6
#define Aid_DPDOnOff_Lte08_M					0xACB7
#define Aid_DPDStatus_Lte08_S					0xACB8
#define Aid_DPDStatus_Lte08_M					0xACB9
#define Aid_DPDErrStatus_Lte08_S				0xACBA
#define Aid_DPDErrStatus_Lte08_M				0xACBB

#define Aid_DPDReset_Lte08_S					0xACBC
#define Aid_DPDReset_Lte08_M					0xACBD
#define Aid_DigFeedBackPwr_Lte08_S				0xACBE
#define Aid_DigFeedBackPwr_Lte08_M				0xACBF

#define Aid_LoweriRoSts							0xACC0

				
#define Aid_CFROnOff_Lte08_S					0xACC1			
#define Aid_CFROnOff_Lte08_M					0xACC2			
#define Aid_CFROnOff_Lte18_S					0xACC3			
#define Aid_CFROnOff_Lte18_M					0xACC4			

#define Aid_CFRThreshold_Lte08_S				0xACC5			
#define Aid_CFRThreshold_Lte08_M				0xACC6			
#define Aid_CFRThreshold_Lte18_S				0xACC7			
#define Aid_CFRThreshold_Lte18_M				0xACC8			

#define Aid_TestPatternOnOff					0xACC9			

#define Aid_SimState							0xACCA			
#define Aid_SimDebugMsg							0xACCB			
#define Aid_SimStart							0xACCC		
#define Aid_SimVswrThreshold					0xACCD
#define Aid_SimAcThreshold						0xACCE
#define Aid_SimPwrThreshold_Mimo				0xACCF
#define Aid_SimPwrThreshold_Siso				0xACD0

#define Aid_TestPatternLoadingSts				0xACD1
#define Aid_TestPatternMode						0xACD2

#define Aid_RoCascaDelay						 0xAD03


#define Aid_CWMeasureResult_Rvs0_3G			0xAD0A
#define Aid_CWMeasureResult_Rvs1_3G			0xAD0B

#define Aid_CWMeasureResult_Rvs0_2G			0xAD0C
#define Aid_CWMeasureResult_Rvs1_2G			0xAD0D

#define Aid_CWMeasureResult_Rvs0_WI			0xAD0E
#define Aid_CWMeasureResult_Rvs1_WI			0xAD0F

#define Aid_CWMeasureResult_Rvs0_3G_SEC3	0xAD10
#define Aid_CWMeasureResult_Rvs1_3G_SEC3	0xAD11

#define Aid_MhuCommPath						0xAD12
#define Aid_AddOnRoCascaDelay			 0xAD13	
#define Aid_HubtoEaiuAmpTemp				0xAD04

#define Aid_DigFeedBackPwr					0xAD14
#define Aid_DigRvs0Attn						0xAD15
#define Aid_FAAlocation_3G					0xAD16

#define Aid_RoCascadeDelayOffsetExt0		0xAD17
#define Aid_RoCascadeDelayOffsetExt1		0xAD18

#define Aid_AmpVswr							0xAD1A
#define Aid_AmpDcVolt						0xAD1C

#define Aid_FwdFPGADelaySet_Lte26_10M_S		0xAD1D		
#define Aid_FwdFPGADelaySet_Lte26_10M_M		0xAD1E		
#define Aid_Rvs0FPGADelaySet_Lte26_10M_S	0xAD1F		
#define Aid_Rvs1FPGADelaySet_Lte26_10M_M	0xAD20		

#define Aid_PauInsert						0xAD25
#if 1	//2018-05-29 2018 PNCR	//2017-11-29
#define Aid_HardClippingCnt					0xAD26
#define Aid_HardClippingLvl					0xAD27		
#define Aid_LofCnt							0xAD28
#define Aid_LofCnt_M						0xAD29
#endif /* NEVER */

#define Aid_Download_Target					0xAE00
#define Aid_FW_Update_Time					0xAE01
#define Aid_FTP_Download_Wait_USE			0xAE02
#define Aid_Download_Status					0xAE03
#define Aid_DownloadProgressRO				0xAE04

#define Aid_DownloadInformation				0xAE05
#define Aid_DownloadStateTopNode			0xAE06
#define Aid_DownloadStateBr					0xAE07
#define Aid_DownloadStateRO					0xAE08

#define Aid_DownloadStateCtrlDTU			0xAE09
#define Aid_DownloadStateDTU    			0xAE0A
#define Aid_DownloadProgressDTU 			0xAE0B

#define Aid_OduRecvSysSubID					0xB018

#define Aid_GreenModeLevel					0xB020
//#define Aid_PimMeasureOnOff					0xB021


#define Aid_PsuReset						0xFF00
#define Aid_FpgaDebug						0xFF01
#define Aid_DigDebug						0xFF02


//#define Aid_Download_Test					0xFF50

#define Aid_PimMainCwToneOnOff				0xE705
#define Aid_PimMimoCwToneOnOff				0xE706
#define Aid__2ndMainCwToneOnOff				0xE707
#define Aid__2ndMimoCwToneOnOff				0xE708

#define Aid_ODU_CwOnOff_Wibro				0xE709

//////////////////////////////////////////////////////////

//bkn 131023 - add Rau Hidden Aid 0xE2~ .  
#define Aid_Rau_PAUTempOffset				0xE201
#define Aid_Rau_FwdOutput0ffset_2G		0xE202
#define Aid_Rau_FwdOutput0ffset_3G		0xE203
#define Aid_Rau_RvsALCLv_2G				0xE204
#define Aid_Rau_RvsALCLv_3G				0xE205
#define Aid_Rau_RvsInputDetect_2G			0xE206
#define Aid_Rau_RvsInputDetect_3G			0xE207

#define Aid_Rau_RvsALCOnOff				0xE228
#define Aid_Rau_PilotOnOff_2G				0xE229
#define Aid_Rau_PilotOnOff_3G				0xE22A

#define Aid_Rau_SPLT_DL_Atten_2G			0xE22B
#define Aid_Rau_SPLT_DL_Atten_3G			0xE22C

#define Aid_Rau_SPLT_UL_Atten_2G			0xE22D
#define Aid_Rau_SPLT_UL_Atten_3G			0xE22E

#define Aid_Rau_FwdAtten_2G				0xE22F
#define Aid_Rau_FwdAttenOffset_2G			0xE230
#define Aid_Rau_FwdCableAtten_2G			0xE231

#define Aid_Rau_FwdCableAtten1_3G			0xE232
#define Aid_Rau_FwdCableAtten2_3G			0xE233
#define Aid_Rau_FwdCableAttenOffset_3G		0xE234

#define Aid_Rau_RvsALCAtten_2G			0xE235
#define Aid_Rau_RvsALCAttenOffset_2G		0xE236
#define Aid_Rau_RvsCableAtten_2G			0xE237

#define Aid_Rau_RvsALCAtten_3G			0xE238
#define Aid_Rau_RvsALCAttenOffset_3G		0xE239
#define Aid_Rau_RvsCableAtten1_3G			0xE23A
#define Aid_Rau_RvsCableAtten2_3G			0xE23B

#define Aid_Rau_RvsOverInLmtSett_2G		0xE23C
#define Aid_Rau_RvsOverInLmtSett_3G		0xE23D

#define Aid_Rau_TableStatus				0xA014

#if 0
#define Aid_Rau_FwdOututAtten_3G			0x0506
#define Aid_Rau_FwdOututAtten_2G			0x0517
#define Aid_Rau_FwdOututAtten_DPD_3G		0x0503
#define Aid_Rau_FwdOututAtten_DPD_2G		0x0514
#endif
//bkn - end.


#define Aid_RHUInstall					0xE401

#define Aid_SDOn_Off					0xF602
#define	Aid_SMS_ALARM					0xE503
#define	Aid_System_Time					0xE504
#define	Aid_Last_SMS_Time				0xE505
#define	Aid_Last_AutoReport				0xE506
#define	Aid_Auto_Remain_Time			0xE507
#define	Aid_AR2_Remain_Time				0xE508
#define	Aid_AR3_Remain_Time				0xE509

#define	Aid_MinCID						0xE50A
#define Aid_ESNCode						0xE50B
#define Aid_ESN_Check					0xF607




#define	Aid_Converter_Temp				0xF600
#define	Aid_Converter_Type				0xF601
#define	Aid_Converter_SWVer				0xF602
#define	Aid_ConverterOnOff_2G			0xF603
#define	Aid_ConverterOnOff_3G			0xF604
#define	Aid_Converter_Reset				0xF605
#define	Aid_W_Tx_CW_Level				0xF607
#define	Aid_SMS_OnOff					0xF608
#define	Aid_C_Tx_CW_Level				0xF609
#define	Aid_C_Rx_CW_Level				0xF60A
#define	Aid_CW_Level					0xF60B
#define	Aid_ShutDownOnOff				0xF60C
#define	Aid_SD_Seqence					0xF60D
#define	Aid_PathLossAtt					0xF60E
#define	Aid_RmtID_Value					0xF60F
#define	Aid_EQU_Att						0xF610
#define	Aid_PassTxAttn_3G				0xF611
#define	Aid_PassRxAttn_3G				0xF612
#define	Aid_PassTxAttn_2G				0xF613
#define	Aid_PassRxAttn_2G				0xF614
#define Aid_AttnOffsetOnOff				0xF61A
#define	Aid_Converter_HWVer				0xF61B

#define Aid_AGS_CW_OnOff				0xF648
#define	Aid_Adc_Value					0xA100
#define	Aid_RmtInsert					0x1D1A
#define	Aid_RauInsert					0x1D1B


#define Aid_2G_Type						0xF668
#define Aid_3G_Type						0xF669
#define Aid_WI_Type						0xF66A
#define Aid_OPT_Type					0xF66B
#define Aid_2G_SWVer					0xF66C
#define Aid_3G_SWVer					0xF66D
#define Aid_WI_SWVer					0xF66E
#define Aid_OPT_SWVer					0xF66F
#define	Aid_AgsAttn						0xF619
#define	Aid_AgsDetOffset				0xF61b			//12E
#define	Aid_CWLevelOffset				0xF60B
#define	Aid_CommCnt						0xF66E


#define Aid_SystemDate					0xF670
#define Aid_SystemTime					0xF671
#define Aid_rFwdInAttn_3G				0xF672
#define Aid_rRvs0Attn_3G				0xF673
#define Aid_rRvs1Attn_3G				0xF674
#define Aid_rFwdAttnOffset_3G			0xF675
#define Aid_rRvs0AttnOffset_3G			0xF676
#define Aid_rRvs1AttnOffset_3G			0xF677
#define Aid_rFwdInAttn_2G				0xF678
#define Aid_rRvs0Attn_2G				0xF679
#define Aid_rRvs1Attn_2G				0xF67A
#define Aid_rFwdAttnOffset_2G			0xF67B
#define Aid_rRvs0AttnOffset_2G			0xF67D
#define Aid_rRvs1AttnOffset_2G			0xF67E

#define Aid_rFwdInAttn_WI0				0xF67F
#define Aid_rRvsAttn_WI0				0xF680
#define Aid_rFwdInAttn_WI1				0xF681
#define Aid_rRvsAttn_WI1				0xF682

#define Aid_RefSignalLow				0xF683

#define Aid_OtruVer						0xF107



// BEACON CASE
#define Aid_FwdPwr_REP_3G				0x1600
#define Aid_FwdOut_REPUpperLmt_3G		0x1601
#define Aid_FwdOut_REPLowerLmt_3G		0x1602
#define Aid_FwdOutAttn_REP_3G			0x1603
#define Aid_FwdInFA_3G					0x1604
#define Aid_FwdOutFA1_3G				0x1605
#define Aid_FwdOutFA2_3G				0x1606

#define Aid_OutSwitchTime_3G			0x1609
#define Aid_OutSwitchAttnOnOff_3G		0x160A
#define Aid_OutSwitchAttn				0x160B
#define Aid_IntBattVolt					0x160C
#define Aid_ExtBattVolt					0x160D
#define Aid_RFPathLossLvl_3G			0x160E
#define Aid_CFRLvl						0x160F
#define Aid_FwdInALCLvl					0x1610

#define	Aid_MhuDetVoltage				0xA800

#if 0
#define	Aid_FwdOutPwrOffset_3G			0xA804
#define Aid_FwdPwrREPOffset_3G			0xA805
#define Aid_RvsInPwrOffset_3G			0xA806
#define	Aid_FwdInAttnTemp_3G			0xA808
#define	Aid_Rvs0AttnTemp_3G				0xA809
#define Aid_FwdInPllFreqOffset_3G		0xA80A
#define Aid_FwdOut1PllFreqOffset_3G		0xA80B
#define Aid_FwdOut2PllFreqOffset_3G		0xA80C
#define Aid_RvsIn1PllFreqOffset_3G		0xA80D
#define Aid_RvsIn2PllFreqOffset_3G		0xA80E
#define Aid_RvsOutPllFreqOffset_3G		0xA80F

#define Aid_FwdInPllFreqTemp_3G			0xA810
#define Aid_FwdOut1PllFreqTemp_3G		0xA811
#define Aid_FwdOut2PllFreqTemp_3G		0xA812
#define Aid_RvsIn1PllFreqTemp_3G		0xA813
#define Aid_RvsIn2PllFreqTemp_3G		0xA814
#define Aid_RvsOutPllFreqTemp_3G		0xA815

#define Aid_Fwd10MHzSelect_3G			0xA820

#define Aid_CFROnOff					0xA831
#define Aid_SCRNum						0xA833
#define Aid_CPICHPwr					0xA834
#define Aid_PSCHPwr						0xA835
#define Aid_SSCHPwr						0xA836
#define Aid_PCCPCHPwr					0xA837
#define Aid_CellBarred					0xA838
#define Aid_ResBarred					0xA839
#define Aid_T_Barred					0xA83A
#define Aid_T_Cell						0xA83B
#define Aid_MeasureSts					0xA83C
#define Aid_MeasurePeriod				0xA83D
#define Aid_RvsInFA1_3G					0xA83E
#define Aid_RvsInFA2_3G					0xA83F

#define Aid_RvsOutFA_3G					0xA840
#define Aid_TXCUSWVer					0xA841
#define Aid_TXCUModel					0xA842
#define Aid_SGCUSWVer					0xA843
#define	Aid_FwdAttn1_3G					0xA847
#define	Aid_FwdAttn2_3G					0xA848
#define	Aid_FwdAttn3_3G					0xA849
#define	Aid_FwdAttn4_3G					0xA84A
#define	Aid_RvsAttn1_3G					0xA84B
#define	Aid_RvsAttn2_3G					0xA84C
#define	Aid_RvsAttn3_3G					0xA84D
#define	Aid_RvsAttn4_3G					0xA84E

#define Aid_FwdPwr_NODEB_3G				0xA850
#define Aid_FwdPwr_HPA_3G				0xA851
#define Aid_RvsOscLvl					0xA852
#define Aid_CurrentHPATemp				0xA853
#define Aid_FwdInAttnOffset_3G			0xA854
#define Aid_FwdOutAttnOffset_3G			0xA855
#define Aid_FwdOutAttnREPOffset_3G		0xA856
#define Aid_FwdOutAttnTemp_3G			0xA857
#define Aid_FwdOutREPTempAttn_3G		0xA858
#define Aid_TotalPwrOnOff_3G			0xA859
#endif





#define Aid_ExtFwdDelayOffset_dig		0xEF05
#define Aid_ExtRvs0DelayOffset_dig		0xEF06
#define Aid_ExtRvs1DelayOffset_dig		0xEF07

//I-storm USE

#define Aid_Inventory_mHubRcm			0xFEA0
#define Aid_Inventory_sHubRcm			0xFEA1
#define Aid_Inventory_eHubRcm			0xFEA2

#define Aid_Inventory_mOduRcm			0xFEA3
#define Aid_Inventory_sOduRcm			0xFEA4

#define Aid_Inventory_Amp_2G_SEC1		0xFEA5
#define Aid_Inventory_Amp_3G_SEC1		0xFEA6
#define Aid_Inventory_Amp_WI_SEC1		0xFEA7

#define Aid_Inventory_Amp_2G_SEC2		0xFEA8
#define Aid_Inventory_Amp_3G_SEC2		0xFEA9
#define Aid_Inventory_Amp_WI_SEC2		0xFEAA
#define Aid_Inventory_Amp_3G_SEC3		0xFEAB

#define Aid_RcuPsuResetCause			0xFEAC

#define Aid_StsConnectionAlarm			0xFEAD
#define Aid_CommAlarm					0xFEAE




#ifdef AID_THREAD_DEBUG
//131031 -- bkn
#define Aid_Debug_Test				0xFEAF	
//1byte Debug Use OnOff
//2byte thread Num
//3byte Tx/Rx OnOff
#endif





//RAU  Doc x
 
#define Aid_Rau_FixTypeSet_3G 			0xE500		//DOC X
#define Aid_Rau_ClearType_2G  			0xFF13		//DOC X

#define Aid_Rau_Model					0xFF11		//DOC X
#define Aid_Rau_BatteryUse				0xFFF0		//DOC X

////////////////////////////////////////////////////////////////////////////////
// End of Header File
///////////////////////////

