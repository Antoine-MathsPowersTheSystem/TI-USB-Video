; [SPASM-ng] 	.nolist
; [SPASM-ng] #define EQU .EQU
; [SPASM-ng] #define equ .EQU
; [SPASM-ng] #define db .DB
; [SPASM-ng] #define DB .DB

#define bcall(xxxx)	rst 28h \ dw xxxx
; [SPASM-ng] .addinstr B_CALL *       EF   3 NOP 1
#define bjump(label) call 50h \ dw label
#define	bcallz(xxxx)	jr nz,$+5 \ rst 28h \ dw xxxx
#define	bcallnz(xxxx)	jr	z,$+5 \ rst 28h \ dw xxxx
#define	bcallc(xxxx)	jr	nc,$+5 \ rst 28h \ dw xxxx
#define	bcallnc(xxxx)	jr	c,$+5	\ rst 28h \ dw xxxx


; [z88dk] Alias avec la casse utilisee par le projet (z80asm distingue les majuscules)
DEFC _HomeUp = $4558
DEFC tAsmCmp = 6Dh

DEFC usermemoff = $89EC 
DEFC _JForceCmd = $402A 
DEFC _homeup = $4558 
DEFC LCD_BUSY_QUICK = $000B 
;======================================================================
; Include File for the TI-83 Plus
; Last Updated 11/09/2001 
;
; Copyright (c) 1999, 2001 Texas Instruments: The Licensed Materials are
; copyrighted by TI. LICENSEE agrees that it will 
; not delete the copyright notice, trademarks or
; protective notices from any copy made by LICENSEE.
;
; Warranty: TI does not warrant that the Licensed Materials will
; be free from errors or will meet your specific requirements.
; The Licensed Materials are made available "AS IS" to LICENSEE.
;
; Limitations: TI MAKES NO WARRANTY OR CONDITION, EITHER EXPRESS
; OR IMPLIED, INCLUDING BUT NOT LIMITED TO ANY IMPLIED
; WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE,
; REGARDING THE LICENSED MATERIALS.  IN NO EVENT SHALL
; TI OR ITS SUPPLIERS BE LIABLE FOR ANY INDIRECT, INCIDENTAL
; OR CONSEQUENTIAL DAMAGES, LOSS OF PROFITS, LOSS OF USE OR DATA, 
; OR INTERRUPTION OF BUSINESS, WHETHER THE ALLEGED DAMAGES ARE
; LABELED IN TORT, CONTRACT OR INDEMNITY.
;
;
;======================================================================
;           System Variable Equates
;======================================================================
;       Entry Points : RclSysTok, StoSysTok
;
DEFC XSCLt = 2 
DEFC YSCLt = 3 
DEFC XMINt = 0Ah 
DEFC XMAXt = 0Bh 
DEFC YMINt = 0Ch 
DEFC YMAXt = 0Dh 
DEFC TMINt = 0Eh 
DEFC TMAXt = 0Fh 
DEFC THETMINt = 10h 
DEFC THETMAXt = 11h 
DEFC TBLMINt = 1Ah 
DEFC PLOTSTARTt = 1Bh 
DEFC NMAXt = 1Dh 
DEFC NMINt = 1Fh 
DEFC TBLSTEPt = 21h 
DEFC TSTEPt = 22h 
DEFC THETSTEPt = 23h 
DEFC DELTAXt = 26h 
DEFC DELTAYt = 27h 
DEFC XFACTt = 28h 
DEFC YFACTt = 29h 
DEFC FINNt = 2Bh 
DEFC FINIt = 2Ch 
DEFC FINPVt = 2Dh 
DEFC FINPMTt = 2Eh 
DEFC FINFVt = 2Fh 
DEFC FINPYt = 30h 
DEFC FINCYt = 31h 
DEFC PLOTSTEPt = 34h 
DEFC XRESt = 36h 
;

;======================================================================
;           Run indicators
;======================================================================
;
DEFC busyPause = 10101010b 
DEFC busyNormal = 11110000b 
;
;======================================================================
; Macro to call base code from an app,
;======================================================================
;
DEFC rBR_CALL = 28h ; NEEDED FOR APPS

DEFC BRT_JUMP0 = 50h 
;

;======================================================================
;           Common subroutine RST numbers  
;======================================================================
;
DEFC rOP1TOOP2 = 1*8 
DEFC rFINDSYM = 2*8 
DEFC rPUSHREALO1 = 3*8 
DEFC rMOV9TOOP1 = 4*8 
DEFC rFPADD = 6*8 
;

;SYMBOLIC_DEBUG_START
;======================================================================
;           Entry points  
;======================================================================
;
DEFC _AbsO1O2Cp = 410Eh 
DEFC _AbsO1PAbsO2 = 405Ah 
DEFC _ACos = 40DEh 
DEFC _ACosH = 40F0h 
DEFC _ACosRad = 40D2h 
DEFC _AdrLEle = 462Dh 
DEFC _AdrMEle = 4609h 
DEFC _AdrMRow = 4606h 
DEFC _AllEq = 4876h 
DEFC _AllocFPS = 43A5h 
DEFC _AllocFPS1 = 43A8h 
DEFC _Angle = 4102h 
DEFC _AnsName = 4B52h 
DEFC _ApdSetup = 4C93h 
DEFC _AppGetCalc = 4C78h 
DEFC _AppGetCbl = 4C75h 
DEFC _AppInit = 404Bh ;***

DEFC _Arc_Unarc = 4FD8h 
DEFC _ASin = 40E4h 
DEFC _ASinH = 40EDh 
DEFC _ASinRad = 40DBh 
DEFC _ATan = 40E1h 
DEFC _ATan2 = 40E7h 
DEFC _ATan2Rad = 40D8h 
DEFC _ATanH = 40EAh 
DEFC _ATanRad = 40D5h 

DEFC _BinOPExec = 4663h 
DEFC _Bit_VertSplit = 4FA8h 
DEFC _BufClr = 5074h 
DEFC _BufCpy = 5071h 

DEFC _CAbs = 4E97h 
DEFC _CAdd = 4E88h 
DEFC _CanAlphIns = 4C69h 
DEFC _CDiv = 4E94h 
DEFC _CDivByReal = 4EBBh 
DEFC _CEtoX = 4EA9h 
DEFC _CFrac = 4EC1h 
DEFC _CheckSplitFlag = 49F0h 
DEFC _Chk_Batt_Low = 50B3h ;***

DEFC _ChkFindSym = 42F1h 
DEFC _CIntgr = 4EC4h 
DEFC _CircCmd = 47D4h 
DEFC _CkInt = 4234h 
DEFC _CkOdd = 4237h 
DEFC _CkOP1C0 = 4225h 
DEFC _CkOP1Cplx = 40FCh 
DEFC _CkOP1FP0 = 4228h 
DEFC _CkOP1Pos = 4258h 
DEFC _CkOP1Real = 40FFh 
DEFC _CkOP2FP0 = 422Bh 
DEFC _CkOP2Pos = 4255h 
DEFC _CkOP2Real = 42DFh 
DEFC _CkPosInt = 4231h 
DEFC _CkValidNum = 4270h 
DEFC _CleanAll = 4A50h 
DEFC _ClearRect = 4D5Ch 
DEFC _ClearRow = 4CEDh 
DEFC _CLine = 4798h 
DEFC _CLineS = 479Bh 
DEFC _CLN = 4EA0h 
DEFC _CLog = 4EA3h 
DEFC _CloseEditBuf = 48D3h ;***

DEFC _CloseEditBufNoR = 476Eh 
DEFC _CloseEditEqu = 496Ch ;***

DEFC _CloseProg = 4A35h 
DEFC _ClrGraphRef = 4A38h 
DEFC _ClrLCD = 4543h 
DEFC _ClrLCDFull = 4540h 
DEFC _ClrLp = 41D1h 
DEFC _ClrOP1S = 425Eh 
DEFC _ClrOP2S = 425Bh 
DEFC _ClrScrn = 4549h 
DEFC _ClrScrnFull = 4546h 
DEFC _ClrTxtShd = 454Ch 
DEFC _CMltByReal = 4EB8h 
DEFC _CmpSyms = 4A4Ah 
DEFC _CMult = 4E8Eh 
DEFC _Conj = 4EB5h 
DEFC _ConvDim = 4B43h 
DEFC _ConvDim00 = 4B46h 
DEFC _ConvLcToLr = 4A23h 
DEFC _ConvLrToLc = 4A56h 
DEFC _ConvOP1 = 4AEFh 
DEFC _COP1Set0 = 4105h 
DEFC _Cos = 40C0h 
DEFC _CosH = 40CCh 
DEFC _CpHLDE = 400Ch 
DEFC _CPoint = 4DC8h 
DEFC _CPointS = 47F5h 
DEFC _CpOP1OP2 = 4111h 
DEFC _CpOP4OP3 = 4108h 
DEFC _CpyO1ToFPS1 = 445Ch 
DEFC _CpyO1ToFPS2 = 446Bh 
DEFC _CpyO1ToFPS3 = 4477h 
DEFC _CpyO1ToFPS4 = 4489h 
DEFC _CpyO1ToFPS5 = 4483h 
DEFC _CpyO1ToFPS6 = 447Dh 
DEFC _CpyO1ToFPS7 = 4480h 
DEFC _CpyO1ToFPST = 444Ah 
DEFC _CpyO2ToFPS1 = 4459h 
DEFC _CpyO2ToFPS2 = 4462h 
DEFC _CpyO2ToFPS3 = 4474h 
DEFC _CpyO2ToFPS4 = 4486h 
DEFC _CpyO2ToFPST = 4444h 
DEFC _CpyO3ToFPS1 = 4453h 
DEFC _CpyO3ToFPS2 = 4465h 
DEFC _CpyO3ToFPST = 4441h 
DEFC _CpyO5ToFPS1 = 4456h 
DEFC _CpyO5ToFPS3 = 4471h 
DEFC _CpyO6ToFPS2 = 4468h 
DEFC _CpyO6ToFPST = 4447h 
DEFC _CpyStack = 4429h 
DEFC _CpyTo1FPS1 = 4432h 
DEFC _CpyTo1FPS10 = 43F3h 
DEFC _CpyTo1FPS11 = 43D8h 
DEFC _CpyTo1FPS2 = 443Bh 
DEFC _CpyTo1FPS3 = 4408h 
DEFC _CpyTo1FPS4 = 440Eh 
DEFC _CpyTo1FPS5 = 43DEh 
DEFC _CpyTo1FPS6 = 43E4h 
DEFC _CpyTo1FPS7 = 43EAh 
DEFC _CpyTo1FPS8 = 43EDh 
DEFC _CpyTo1FPS9 = 43F6h 
DEFC _CpyTo1FPST = 4423h 
DEFC _CpyTo2FPS1 = 442Fh 
DEFC _CpyTo2FPS2 = 4438h 
DEFC _CpyTo2FPS3 = 4402h 
DEFC _CpyTo2FPS4 = 43F9h 
DEFC _CpyTo2FPS5 = 43DBh 
DEFC _CpyTo2FPS6 = 43E1h 
DEFC _CpyTo2FPS7 = 43E7h 
DEFC _CpyTo2FPS8 = 43F0h 
DEFC _CpyTo2FPST = 4420h 
DEFC _CpyTo3FPS1 = 442Ch 
DEFC _CpyTo3FPS2 = 4411h 
DEFC _CpyTo3FPST = 441Dh 
DEFC _CpyTo4FPST = 441Ah 
DEFC _CpyTo5FPST = 4414h 
DEFC _CpyTo6FPS2 = 43FFh 
DEFC _CpyTo6FPS3 = 43FCh 
DEFC _CpyTo6FPST = 4417h 
DEFC _CpyToFPS1 = 445Fh 
DEFC _CpyToFPS2 = 446Eh 
DEFC _CpyToFPS3 = 447Ah 
DEFC _CpyToFPST = 444Dh 
DEFC _CpyToStack = 4450h 
DEFC _Create0Equ = 432Ah 
DEFC _CreateAppVar = 4E6Ah 
DEFC _CreateCList = 431Bh 
DEFC _CreateCplx = 430Ch 
DEFC _CreateEqu = 4330h 
DEFC _CreatePair = 4B0Dh 
DEFC _CreatePict = 4333h 
DEFC _CreateProg = 4339h 
DEFC _CreateProtProg = 4E6Dh 
DEFC _CreateReal = 430Fh 
DEFC _CreateRList = 4315h 
DEFC _CreateRMat = 4321h 
DEFC _CreateStrng = 4327h 
DEFC _CRecip = 4E91h 
DEFC _CSqRoot = 4E9Dh 
DEFC _CSquare = 4E8Bh 
DEFC _CSub = 4E85h 
DEFC _CTenX = 4EA6h 
DEFC _CTrunc = 4EBEh 
DEFC _Cube = 407Bh 
DEFC _CursorOff = 45BEh 
DEFC _CursorOn = 45C4h 
DEFC _CXrootY = 4EACh 
DEFC _CYtoX = 4EB2h 

DEFC _DarkLine = 47DDh 
DEFC _DarkPnt = 47F2h 
DEFC _DataSize = 436Ch 
DEFC _DataSizeA = 4369h 
DEFC _DeallocFPS = 439Fh 
DEFC _DeallocFPS1 = 43A2h 
DEFC _DecO1Exp = 4267h 
DEFC _DelListEl = 4A2Fh 
DEFC _DelMem = 4357h 
DEFC _DelRes = 4A20h 
DEFC _DelVar = 4351h 
DEFC _DelVarArc = 4FC6h 
DEFC _DelVarNoArc = 4FC9h 
DEFC _DisableApd = 4C84h 
DEFC _Disp = 4F45h 
DEFC _DispDone = 45B5h 
DEFC _DispEOL = 45A6h 
DEFC _DispHL = 4507h 
DEFC _DisplayImage = 4D9Bh 
DEFC _DispMenuTitle = 5065h 
DEFC _DispOP1A = 4BF7h 
DEFC _DivHLBy10 = 400Fh 
DEFC _DivHLByA = 4012h 
DEFC _DrawCirc2 = 4C66h 
DEFC _DrawCmd = 48C1h 
DEFC _DrawRectBorder = 4D7Dh 
DEFC _DrawRectBorderClear = 4D8Ch 
DEFC _DToR = 4075h 

DEFC _EditProg = 4A32h 
DEFC _EnableApd = 4C87h 
DEFC _EnoughMem = 42FDh 
DEFC _EOP1NotReal = 4279h 
DEFC _Equ_or_NewEqu = 42C4h 
DEFC _EraseEOL = 4552h 
DEFC _EraseRectBorder = 4D86h 
DEFC _ErrArgument = 44ADh 
DEFC _ErrBadGuess = 44CBh 
DEFC _ErrBreak = 44BFh 
DEFC _ErrD_OP1_0 = 42D3h 
DEFC _ErrD_OP1_LE_0 = 42D0h 
DEFC _ErrD_OP1Not_R = 42CAh 
DEFC _ErrD_OP1NotPos = 42C7h 
DEFC _ErrD_OP1NotPosInt = 42CDh 
DEFC _ErrDataType = 44AAh 
DEFC _ErrDimension = 44B3h 
DEFC _ErrDimMismatch = 44B0h 
DEFC _ErrDivBy0 = 4498h 
DEFC _ErrDomain = 449Eh 
DEFC _ErrIncrement = 44A1h 
DEFC _ErrInvalid = 44BCh 
DEFC _ErrIterations = 44C8h 
DEFC _ErrLinkXmit = 44D4h 
DEFC _ErrMemory = 44B9h 
DEFC _ErrNon_Real = 44A4h 
DEFC _ErrNonReal = 4A8Ch 
DEFC _ErrNotEnoughMem = 448Ch 
DEFC _ErrOverflow = 4495h 
DEFC _ErrSignChange = 44C5h 
DEFC _ErrSingularMat = 449Bh 
DEFC _ErrStat = 44C2h 
DEFC _ErrStatPlot = 44D1h 
DEFC _ErrSyntax = 44A7h 
DEFC _ErrTolTooSmall = 44CEh 
DEFC _ErrUndefined = 44B6h 
DEFC _EToX = 40B4h 
DEFC _Exch9 = 43D5h 
DEFC _ExLp = 4222h 
DEFC _ExpToHex = 424Fh 

DEFC _Factorial = 4B85h 
DEFC _FillRect = 4D62h 
DEFC _FillRectPattern = 4D89h 
DEFC _Find_Parse_Formula = 4AF2h 
DEFC _FindAlphaDn = 4A47h 
DEFC _FindAlphaUp = 4A44h 
DEFC _FindApp = 4C4Eh 
DEFC _FindAppDn = 4C4Bh 
DEFC _FindAppNumPages = 509Bh 
DEFC _FindAppUp = 4C48h 
DEFC _FindSym = 42F4h 
DEFC _FiveExec = 467Eh 
DEFC _FixTempCnt = 4A3Bh 
DEFC _FlashToRam = 5017h 
DEFC _ForceFullScreen = 508Fh 
DEFC _FormBase = 50AAh 
DEFC _FormDCplx = 4996h 
DEFC _FormEReal = 4990h 
DEFC _FormReal = 4999h 
DEFC _FourExec = 467Bh 
DEFC _FPAdd = 4072h 
DEFC _FPDiv = 4099h 
DEFC _FPMult = 4084h 
DEFC _FPRecip = 4096h 
DEFC _FPSquare = 4081h 
DEFC _FPSub = 406Fh 
DEFC _Frac = 4093h 

DEFC _Get_Tok_Strng = 4594h ;***

DEFC _GetBaseVer = 4C6Fh 
DEFC _GetCSC = 4018h 
DEFC _GetKey = 4972h 
DEFC _GetLToOP1 = 4636h 
DEFC _GetMToOP1 = 4615h 
DEFC _GetSysInfo = 50DDh ; v. 1.13+ only

DEFC _GetTokLen = 4591h ;***

DEFC _GrBufClr = 4BD0h 
DEFC _GrBufCpy = 486Ah 
DEFC _GrphCirc = 47D7h 

DEFC _HLTimes9 = 40F9h 
DEFC _HorizCmd = 48A6h 
DEFC _HTimesL = 4276h 

DEFC _IBounds = 4C60h 
DEFC _IBoundsFull = 4D98h 
DEFC _ILine = 47E0h 
DEFC _IncLstSize = 4A29h 
DEFC _InsertList = 4A2Ch 
DEFC _InsertMem = 42F7h 
DEFC _Int = 40A5h 
DEFC _Intgr = 405Dh 
DEFC _InvCmd = 48C7h 
DEFC _InvertRect = 4D5Fh 
DEFC _InvOP1S = 408Dh 
DEFC _InvOP1SC = 408Ah 
DEFC _InvOP2S = 4090h 
DEFC _InvSub = 4063h 
DEFC _IOffset = 4C63h 
DEFC _IPoint = 47E3h 
DEFC _IsA2ByteTok = 42A3h ;***

DEFC _IsEditEmpty = 492Dh ;***


DEFC _JError = 44D7h 
DEFC _JErrorNo = 4000h 
DEFC _JForceCmdNoChar = 4027h 
DEFC _JForceGraphKey = 5005h 
DEFC _JForceGraphNoKey = 5002h 

DEFC _KeyToString = 45CAh 

DEFC _LCD_DRIVERON = 4978h ;***

DEFC _LdHLind = 4009h ;***

DEFC _LineCmd = 48ACh 
DEFC _LnX = 40ABh 
DEFC _Load_SFont = 4783h 
DEFC _LoadCIndPaged = 501Dh 
DEFC _LoadDEIndPaged = 501Ah 
DEFC _LoadPattern = 4CB1h 
DEFC _LogX = 40AEh 

DEFC _Max = 4057h 
DEFC _MemChk = 42E5h 
DEFC _MemClear = 4C30h 
DEFC _MemSet = 4C33h 
DEFC _Min = 4054h 
DEFC _Minus1 = 406Ch 
DEFC _Mov10B = 415Ch 
DEFC _Mov18B = 47DAh 
DEFC _Mov7B = 4168h 
DEFC _Mov8B = 4165h 
DEFC _Mov9B = 415Fh 
DEFC _Mov9OP1OP2 = 417Dh 
DEFC _Mov9OP2Cp = 410Bh 
DEFC _Mov9ToOP1 = 417Ah 
DEFC _Mov9ToOP2 = 4180h 
DEFC _MovFrOP1 = 4183h 

DEFC _NewLine = 452Eh ;***


DEFC _OneVar = 4BA3h 
DEFC _OP1ExOP2 = 421Fh 
DEFC _OP1ExOP3 = 4219h 
DEFC _OP1ExOP4 = 421Ch 
DEFC _OP1ExOP5 = 420Dh 
DEFC _OP1ExOP6 = 4210h 
DEFC _OP1ExpToDec = 4252h 
DEFC _OP1Set0 = 41BFh 
DEFC _OP1Set1 = 419Bh 
DEFC _OP1Set2 = 41A7h 
DEFC _OP1Set3 = 41A1h 
DEFC _OP1Set4 = 419Eh 
DEFC _OP1ToOP2 = 412Fh 
DEFC _OP1ToOP3 = 4123h 
DEFC _OP1ToOP4 = 4117h 
DEFC _OP1ToOP5 = 4153h 
DEFC _OP1ToOP6 = 4150h 
DEFC _OP2ExOP4 = 4213h 
DEFC _OP2ExOP5 = 4216h 
DEFC _OP2ExOP6 = 4207h 
DEFC _OP2Set0 = 41BCh 
DEFC _OP2Set1 = 41ADh 
DEFC _OP2Set2 = 41AAh 
DEFC _OP2Set3 = 4198h 
DEFC _OP2Set4 = 4195h 
DEFC _OP2Set5 = 418Fh 
DEFC _OP2Set60 = 4AB0h 
DEFC _OP2Set8 = 418Ch 
DEFC _OP2SetA = 4192h 
DEFC _OP2ToOP1 = 4156h 
DEFC _OP2ToOP3 = 416Eh 
DEFC _OP2ToOP4 = 411Ah 
DEFC _OP2ToOP5 = 414Ah 
DEFC _OP2ToOP6 = 414Dh 
DEFC _OP3Set0 = 41B9h 
DEFC _OP3Set1 = 4189h 
DEFC _OP3Set2 = 41A4h 
DEFC _OP3ToOP1 = 413Eh 
DEFC _OP3ToOP2 = 4120h 
DEFC _OP3ToOP4 = 4114h 
DEFC _OP3ToOP5 = 4147h 
DEFC _OP4Set0 = 41B6h 
DEFC _OP4Set1 = 4186h 
DEFC _OP4ToOP1 = 4138h 
DEFC _OP4ToOP2 = 411Dh 
DEFC _OP4ToOP3 = 4171h 
DEFC _OP4ToOP5 = 4144h 
DEFC _OP4ToOP6 = 4177h 
DEFC _OP5ExOP6 = 420Ah 
DEFC _OP5Set0 = 41B3h 
DEFC _OP5ToOP1 = 413Bh 
DEFC _OP5ToOP2 = 4126h 
DEFC _OP5ToOP3 = 4174h 
DEFC _OP5ToOP4 = 412Ch 
DEFC _OP5ToOP6 = 4129h 
DEFC _OP6ToOP1 = 4135h 
DEFC _OP6ToOP2 = 4132h 
DEFC _OP6ToOP5 = 4141h 
DEFC _OutputExpr = 4BB2h 

DEFC _PagedGet = 5023h 
DEFC _ParseInp = 4A9Bh 
DEFC _PDspGrph = 48A3h 
DEFC _PixelTest = 48B5h 
DEFC _Plus1 = 4069h 
DEFC _PointCmd = 48B2h 
DEFC _PointOn = 4C39h 
DEFC _PopMCplxO1 = 436Fh ;***

DEFC _PopOP1 = 437Eh 
DEFC _PopOP3 = 437Bh 
DEFC _PopOP5 = 4378h 
DEFC _PopReal = 4393h 
DEFC _PopRealO1 = 4390h 
DEFC _PopRealO2 = 438Dh 
DEFC _PopRealO3 = 438Ah 
DEFC _PopRealO4 = 4387h 
DEFC _PopRealO5 = 4384h 
DEFC _PopRealO6 = 4381h 
DEFC _PosNo0Int = 422Eh 
DEFC _PToR = 40F3h 
DEFC _PushMCplxO1 = 43CFh ;***

DEFC _PushMCplxO3 = 43C6h ;***

DEFC _PushOP1 = 43C9h 
DEFC _PushOP3 = 43C3h 
DEFC _PushOP5 = 43C0h 
DEFC _PushReal = 43BDh 
DEFC _PushRealO1 = 43BAh 
DEFC _PushRealO2 = 43B7h 
DEFC _PushRealO3 = 43B4h 
DEFC _PushRealO4 = 43B1h 
DEFC _PushRealO5 = 43AEh 
DEFC _PushRealO6 = 43ABh 
DEFC _PutAway = 4039h ;***

DEFC _PutC = 4504h 
DEFC _PutMap = 4501h 
DEFC _PutPS = 4510h 
DEFC _PutPSB = 450dh ;***

DEFC _PutS = 450Ah 
DEFC _PutTokString = 4960h 
DEFC _PutToL = 4645h 
DEFC _PutToMat = 461Eh 

DEFC _RandInit = 4B7Fh 
DEFC _Random = 4B79h 
DEFC _Rcl_StatVar = 42DCh 
DEFC _RclAns = 4AD7h 
DEFC _RclGDB2 = 47D1h 
DEFC _RclN = 4ADDh 
DEFC _RclSysTok = 4AE6h 
DEFC _RclVarSym = 4AE3h 
DEFC _RclX = 4AE0h 
DEFC _RclY = 4ADAh 
DEFC _Rec1stByte = 4EFAh 
DEFC _Rec1stByteNC = 4EFDh 
DEFC _RecAByteIO = 4F03h 
DEFC _RedimMat = 4A26h 
DEFC _Regraph = 488Eh 
DEFC _ReleaseBuffer = 4771h ;***

DEFC _ReloadAppEntryVecs = 4C36h 
DEFC _RestoreDisp = 4870h 
DEFC _RName = 427Fh 
DEFC _RndGuard = 409Fh 
DEFC _RnFx = 40A2h 
DEFC _Round = 40A8h 
DEFC _RToD = 4078h 
DEFC _RToP = 40F6h 
DEFC _RunIndicOff = 4570h 
DEFC _RunIndicOn = 456Dh 

DEFC _SaveDisp = 4C7Bh 
DEFC _SendAByte = 4EE5h 
DEFC _SendVarCmd = 4A14h ;***

DEFC _SetAllPlots = 4FCCh 
DEFC _SetExSpeed = 50BFh ; v. 1.13+ only

DEFC _SetFuncM = 4840h 
DEFC _SetNorm_Vals = 49FCh 
DEFC _SetParM = 4849h 
DEFC _SetPolM = 4846h 
DEFC _SetSeqM = 4843h 
DEFC _SetTblGraphDraw = 4C00h 
DEFC _SetupPagedPtr = 5020h 
DEFC _SetXXOP1 = 478Ch 
DEFC _SetXXOP2 = 478Fh 
DEFC _SetXXXXOP2 = 4792h 
DEFC _SFont_Len = 4786h 
DEFC _Sin = 40BDh 
DEFC _SinCosRad = 40BAh 
DEFC _SinH = 40CFh 
DEFC _SinHCosH = 40C6h 
DEFC _SqRoot = 409Ch 
DEFC _SrchVLstDn = 4F12h 
DEFC _SrchVLstUp = 4F0Fh 
DEFC _SStringLength = 4CB4h 
DEFC _StMatEl = 4AE9h 
DEFC _StoAns = 4ABFh 
DEFC _StoGDB2 = 47CEh 
DEFC _StoN = 4ACBh 
DEFC _StoOther = 4AD4h 
DEFC _StoR = 4AC5h 
DEFC _StoRand = 4B7Ch 
DEFC _StoSysTok = 4ABCh 
DEFC _StoT = 4ACEh 
DEFC _StoTheta = 4AC2h 
DEFC _StoX = 4AD1h 
DEFC _StoY = 4AC8h 
DEFC _StrCopy = 44E3h 
DEFC _StrLength = 4C3Fh 

DEFC _Tan = 40C3h 
DEFC _TanH = 40C9h 
DEFC _TanLnF = 48BBh 
DEFC _TenX = 40B7h 
DEFC _ThetaName = 427Ch 
DEFC _ThreeExec = 4675h 
DEFC _Times2 = 4066h 
DEFC _TimesPt5 = 407Eh 
DEFC _TName = 428Eh 
DEFC _ToFrac = 4657h 
DEFC _Trunc = 4060h 

DEFC _UCLineS = 4795h 
DEFC _UnLineCmd = 48AFh 
DEFC _UnOPExec = 4672h 

DEFC _VertCmd = 48A9h 
DEFC _VPutMap = 455Eh 
DEFC _VPutS = 4561h 
DEFC _VPutSN = 4564h 
DEFC _VtoWHLDE = 47FBh 


DEFC _XftoI = 4804h 
DEFC _Xitof = 47FEh 
DEFC _XName = 4288h 
DEFC _XRootY = 479Eh 

DEFC _YftoI = 4801h 
DEFC _YName = 428Bh 
DEFC _YToX = 47A1h 

DEFC _Zero16D = 41B0h 
DEFC _ZeroOP = 41CEh 
DEFC _ZeroOP1 = 41C5h 
DEFC _ZeroOP2 = 41C8h 
DEFC _ZeroOP3 = 41CBh 
DEFC _ZmDecml = 484Fh 
DEFC _ZmFit = 485Bh 
DEFC _ZmInt = 484Ch 
DEFC _ZmPrev = 4852h 
DEFC _ZmSquare = 485Eh 
DEFC _ZmStats = 47A4h 
DEFC _ZmTrig = 4861h 
DEFC _ZmUsr = 4855h 
DEFC _ZooDefault = 4867h 
;
;======================================================================
;           System-defined RAM Variable Address Equates
;======================================================================
;

DEFC ramStart = 8000h 
DEFC appData = 8000h 
DEFC ramCode = 8100h 
DEFC ramCodeEnd = 822Fh 
DEFC baseAppBrTab = 8230h 
DEFC bootTemp = 8251h 
DEFC appSearchPage = 82A3h 
DEFC tempSwapArea = 82A5h 
DEFC appID = 838Dh 
DEFC ramReturnData = 83EDh 
DEFC arcInfo = 83EEh 
DEFC savedArcInfo = 8406h 
DEFC appInfo = 8432h 
DEFC appBank_jump = 843Ch 
DEFC appPage = 843Eh 
DEFC kbdScanCode = 843Fh 
DEFC kbdKey = 8444h 
DEFC kbdGetKy = 8445h 
DEFC keyExtend = 8446h 
DEFC contrast = 8447h 
DEFC apdSubTimer = 8448h 
DEFC apdTimer = 8449h 
DEFC curTime = 844Ah 
DEFC curRow = 844Bh 
DEFC curCol = 844Ch 
DEFC curOffset = 844Dh 
DEFC curUnder = 844Eh 
DEFC curY = 844Fh 
DEFC curType = 8450h 
DEFC curXRow = 8451h 
DEFC prevDData = 8452h 
DEFC lFont_record = 845Ah 
DEFC sFont_record = 8462h 
DEFC tokVarPtr = 846Ah 
DEFC tokLen = 846Ch 
DEFC indicMem = 846Eh 
DEFC indicCounter = 8476h 
DEFC indicBusy = 8477h 
DEFC OP1 = 8478h 
DEFC OP1M = 847Ah 
DEFC OP2 = 8483h 
DEFC OP2M = 8485h 
DEFC OP2EXT = 848Ch 
DEFC OP3 = 848Eh 
DEFC OP3M = 8490h 
DEFC OP4 = 8499h 
DEFC OP4M = 849Bh 
DEFC OP5 = 84A4h 
DEFC OP5M = 84A6h 
DEFC OP6 = 84AFh 
DEFC OP6M = 84B1h 
DEFC OP6EXT = 84B8h 
DEFC progToEdit = 84BFh 
DEFC nameBuff = 84C7h 
DEFC equ_edit_save = 84D2h 
DEFC iMathPtr1 = 84D3h 
DEFC iMathPtr2 = 84D5h 
DEFC iMathPtr3 = 84D7h 
DEFC iMathPtr4 = 84D9h 
DEFC iMathPtr5 = 84DBh 
DEFC chkDelPtr1 = 84DDh 
DEFC chkDelPtr2 = 84DFh 
DEFC insDelPtr = 84E1h 
DEFC upDownPtr = 84E3h 
DEFC fOutDat = 84E5h 
DEFC asm_data_ptr1 = 84EBh 
DEFC asm_data_ptr2 = 84EDh 
DEFC asm_sym_ptr1 = 84EFh 
DEFC asm_sym_ptr2 = 84F1h 
DEFC asm_ram = 84F3h 
DEFC asm_ind_call = 8507h 
DEFC textShadow = 8508h 
DEFC textShadCur = 8588h 
DEFC textShadTop = 858Ah 
DEFC textShadAlph = 858Bh 
DEFC textShadIns = 858Ch 
DEFC cxMain = 858Dh 
DEFC cxPPutAway = 858Fh 
DEFC cxPutAway = 8591h 
DEFC cxRedisp = 8593h 
DEFC cxErrorEP = 8595h 
DEFC cxSizeWind = 8597h 
DEFC cxPage = 8599h 
DEFC cxCurApp = 859Ah 
DEFC cxPrev = 859Bh 
DEFC monQH = 85AAh 
DEFC monQT = 85ABh 
DEFC monQueue = 85ACh 
DEFC onSP = 85BCh 
DEFC promptRow = 85C0h 
DEFC promptCol = 85C1h 
DEFC promptIns = 85C2h 
DEFC promptShift = 85C3h 
DEFC promptRet = 85C4h 
DEFC promptValid = 85C6h 
DEFC promptTop = 85C8h 
DEFC promptCursor = 85CAh 
DEFC promptTail = 85CCh 
DEFC promptBtm = 85CEh 
DEFC varType = 85D0h 
DEFC varCurrent = 85D1h 
DEFC varClass = 85D9h 
DEFC menuActive = 85DCh 
DEFC menuAppDepth = 85DDh 
DEFC MenuCurrent = 85DEh 
DEFC ProgCurrent = 85E8h 
DEFC userMenuSA = 85FEh 
DEFC ioPrompt = 865Fh 
DEFC dImageWidth = 8660h 
DEFC RectFillPHeight = 8660h 
DEFC RectFillPWidth = 8661h 
DEFC RectFillPattern = 8662h 
DEFC ioFlag = 8670h 
DEFC sndRecState = 8672h 
DEFC ioErrState = 8673h 
DEFC header = 8674h 
DEFC ioData = 867Dh 
DEFC ioNewData = 8689h 
DEFC bakHeader = 868Bh 
DEFC penCol = 86D7h 
DEFC penRow = 86D8h 
DEFC rclQueue = 86D9h 
DEFC rclQueueEnd = 86DBh 
DEFC errNo = 86DDh 
DEFC errSP = 86DEh 
DEFC errOffset = 86E0h 
DEFC saveSScreen = 86ECh 
DEFC bstCounter = 89EEh 
DEFC flags = 89F0h 
DEFC statVars = 8A3Ah 
DEFC anovaf_vars = 8C17h 
DEFC infVars = 8C4Dh 
DEFC curGStyle = 8D17h 
DEFC curGY = 8D18h 
DEFC curGX = 8D19h 
DEFC curGY2 = 8D1Ah 
DEFC curGX2 = 8D1Bh 
DEFC freeSaveY = 8D1Ch 
DEFC freeSaveX = 8D1Dh 
DEFC XOffset = 8DA1h 
DEFC YOffset = 8DA2h 
DEFC lcdTallP = 8DA3h 
DEFC pixWideP = 8DA4h 
DEFC pixWide_m_1 = 8DA5h 
DEFC pixWide_m_2 = 8DA6h 
DEFC lastEntryPTR = 8DA7h 
DEFC lastEntryStk = 8DA9h 
DEFC numLastEntries = 8E29h 
DEFC currLastEntry = 8E2Ah 
DEFC curInc = 8E67h 
DEFC uXmin = 8E7Eh 
DEFC uXmax = 8E87h 
DEFC uXscl = 8E90h 
DEFC uYmin = 8E99h 
DEFC uYmax = 8EA2h 
DEFC uYscl = 8EABh 
DEFC uThetMin = 8EB4h 
DEFC uThetMax = 8EBDh 
DEFC uThetStep = 8EC6h 
DEFC uTmin = 8ECFh 
DEFC uTmax = 8ED8h 
DEFC uTStep = 8EE1h 
DEFC uPlotStart = 8EEAh 
DEFC unMax = 8EF3h 
DEFC uu0 = 8EFCh 
DEFC uv0 = 8F05h 
DEFC unMin = 8F0Eh 
DEFC uu02 = 8F17h 
DEFC uv02 = 8F20h 
DEFC uw0 = 8F29h 
DEFC uPlotStep = 8F32h 
DEFC uXres = 8F3Bh 
DEFC uw02 = 8F44h 
DEFC Xmin = 8F50h 
DEFC Xmax = 8F59h 
DEFC Xscl = 8F62h 
DEFC Ymin = 8F6Bh 
DEFC Ymax = 8F74h 
DEFC Yscl = 8F7Dh 
DEFC ThetaMin = 8F86h 
DEFC ThetaMax = 8F8Fh 
DEFC ThetaStep = 8F98h 
DEFC TminPar = 8FA1h 
DEFC TmaxPar = 8FAAh 
DEFC Tstep = 8FB3h 
DEFC PlotStart = 8FBCh 
DEFC nMax = 8FC5h 
DEFC u0 = 8FCEh 
DEFC v0 = 8FD7h 
DEFC nMin = 8FE0h 
DEFC u02 = 8FE9h 
DEFC v02 = 8FF2h 
DEFC w0 = 8FFBh 
DEFC PlotStep = 9004h 
DEFC XresO = 900Dh 
DEFC w02 = 9016h 
DEFC un1 = 901Fh 
DEFC un2 = 9028h 
DEFC vn1 = 9031h 
DEFC vn2 = 903Ah 
DEFC wn1 = 9043h 
DEFC wn2 = 904Ch 
DEFC fin_N = 9055h 
DEFC fin_I = 905Eh 
DEFC fin_PV = 9067h 
DEFC fin_PMT = 9070h 
DEFC fin_FV = 9079h 
DEFC fin_PY = 9082h 
DEFC fin_CY = 908Bh 
DEFC cal_N = 9094h 
DEFC cal_I = 909Dh 
DEFC cal_PV = 90A6h 
DEFC cal_PMT = 90AFh 
DEFC cal_FV = 90B8h 
DEFC cal_PY = 90C1h 
DEFC smallEditRAM = 90D3h 
DEFC XFact = 913Fh 
DEFC YFact = 9148h 
DEFC Xres_int = 9151h 
DEFC deltaX = 9152h 
DEFC deltaY = 915Bh 
DEFC shortX = 9164h 
DEFC shortY = 916Dh 
DEFC lower = 9176h 
DEFC upper = 917Fh 
DEFC XOutSym = 918Ch 
DEFC XOutDat = 918Eh 
DEFC YOutSym = 9190h 
DEFC YOutDat = 9192h 
DEFC inputSym = 9194h 
DEFC inputDat = 9196h 
DEFC prevData = 9198h 
DEFC TblMin = 92B3h 
DEFC TblStep = 92BCh 
DEFC plotSScreen = 9340h 
DEFC seed1 = 9640h 
DEFC seed2 = 9649h 
DEFC cmdShadow = 966Eh 
DEFC cmdShadCur = 96EEh 
DEFC cmdShadAlph = 96F0h 
DEFC cmdShadIns = 96F1h 
DEFC cmdCursor = 96F2h 
DEFC editTop = 96F4h 
DEFC editCursor = 96F6h 
DEFC editTail = 96F8h 
DEFC editBtm = 96FAh 
DEFC editSym = 9706h 
DEFC editDat = 9708h 
DEFC winTop = 97A5h 
DEFC winBtm = 97A6h 
DEFC winLeftEdge = 97A7h 
DEFC winLeft = 97A8h 
DEFC winAbove = 97AAh 
DEFC winRow = 97ACh 
DEFC winCol = 97AEh 
DEFC fmtDigits = 97B0h 
DEFC fmtString = 97B1h 
DEFC fmtConv = 97F2h 
DEFC fmtLeft = 9804h 
DEFC fmtIndex = 9806h 
DEFC fmtMatSym = 9808h 
DEFC fmtMatMem = 980Ah 
DEFC EQS = 980Ch 
DEFC tSymPtr1 = 9818h 
DEFC tSymPtr2 = 981Ah 
DEFC chkDelPtr3 = 981Ch 
DEFC chkDelPtr4 = 981Eh 
DEFC tempMem = 9820h 
DEFC fpBase = 9822h 
DEFC FPS = 9824h 
DEFC OPBase = 9826h 
DEFC OPS = 9828h 
DEFC pTempCnt = 982Ah 
DEFC cleanTmp = 982Ch 
DEFC pTemp = 982Eh 
DEFC progPtr = 9830h 
DEFC newDataPtr = 9832h 
DEFC pagedCount = 9834h 
DEFC pagedPN = 9835h 
DEFC pagedGetPtr = 9836h 
DEFC pagedPutPtr = 9838h 
DEFC pagedBuf = 983Ah 
DEFC appErr1 = 984Dh 
DEFC appErr2 = 985Ah 
DEFC flashByte1 = 9867h 
DEFC flashByte2 = 9868h 
DEFC freeArcBlock = 9869h 
DEFC arcPage = 986Bh 
DEFC arcPtr = 986Ch 
DEFC appRawKeyHandle = 9870h 
DEFC appBackUpScreen = 9872h 
DEFC customHeight = 9B72h 
DEFC localLanguage = 9B73h 
DEFC cursorHookPtr = 9B7Ch 
DEFC rawKeyHookPtr = 9B84h 
DEFC getKeyHookPtr = 9B88h 
DEFC fontHookPtr = 9B9Ch 
DEFC restartClr = 9BD0h 
DEFC localTokStr = 9D65h 
DEFC keyForStr = 9D76h 
DEFC keyToStrRam = 9D77h 
DEFC sedMonSp = 9D88h 
DEFC bpSave = 9D8Ah 
DEFC userMem = 9D95h 
DEFC symTable = 0FE66h 

;SYMBOLIC_DEBUG_END
;
;======================================================================
;		Language localization equates
;======================================================================
DEFC LANG_NEUTRAL = 00h 
DEFC LANG_DANISH = 06h 
DEFC LANG_DUTCH = 13h 
DEFC LANG_ENGLISH = 09h 
DEFC LANG_FINNISH = 0bh 
DEFC LANG_FRENCH = 0ch 
DEFC LANG_GERMAN = 07h 
DEFC LANG_HUNGARIAN = 0eh 
DEFC LANG_ITALIAN = 10h 
DEFC LANG_NORWEGIAN = 14h 
DEFC LANG_POLISH = 15h 
DEFC LANG_PORTUGUESE = 16h 
DEFC LANG_SPANISH = 0ah 
DEFC LANG_SWEDISH = 1dh 

DEFC SUBLANG_NEUTRAL = 00h ; language neutral

DEFC SUBLANG_DUTCH = 01h ; Dutch

DEFC SUBLANG_ENGLISH_US = 01h ; English (USA)

DEFC SUBLANG_FRENCH = 01h ; French

DEFC SUBLANG_GERMAN = 01h ; German

DEFC SUBLANG_ITALIAN = 01h ; Italian

DEFC SUBLANG_NORWEGIAN_BOKMAL = 01h ; Norwegian (Bokmal)

DEFC SUBLANG_PORTUGUESE = 02h ; Portuguese

DEFC SUBLANG_SPANISH = 01h ; Spanish (Castilian)



;======================================================================
;           Error handler equates/macros 
;======================================================================
;
DEFC APP_PUSH_ERRORH = 59h 
DEFC APP_POP_ERRORH = 5Ch 
;
#define AppOnErr xxxx	ld HL,xxxx \ CALL APP_PUSH_ERRORH
#define AppOffErr		CALL	APP_POP_ERRORH
;
;======================================================================
;           System and State Flags
;======================================================================
;

DEFC trigFlags = 0 ;Trigonometry mode settings

DEFC trigDeg = 2 ; 1=degrees, 0=radians


DEFC kbdFlags = 0 ;Keyboard scan

DEFC kbdSCR = 3 ; 1=scan code ready

DEFC kbdKeyPress = 4 ; 1=key has been pressed


DEFC doneFlags = 0 ;display "Done"

DEFC donePrgm = 5 ; 1=display "Done" after prgm


DEFC ioDelFlag = 0 
DEFC inDelete = 0 ;1 = DELETE SCREEN 


;----------------------------------------------------------------------
DEFC editFlags = 1 
DEFC editOpen = 2 ; 1=edit buffer is open


DEFC monFlags = 1 ;monitor flags

DEFC monAbandon = 4 ; 1=don't start any long process

				; in put away (#715)
;----------------------------------------------------------------------
DEFC plotFlags = 2 ;plot generation flags

DEFC plotLoc = 1 ; 0=bkup & display, 1=display only

DEFC plotDisp = 2 ; 1=plot is in display, 0=text in display



DEFC grfModeFlags = 2 ;graph mode settings

DEFC grfFuncM = 4 ; 1=function graph

DEFC grfPolarM = 5 ; 1=polar graph

DEFC grfParamM = 6 ; 1=parametric graph

DEFC grfRecurM = 7 ; 1=RECURSION graph


DEFC graphFlags = 3 
DEFC graphDraw = 0 ; 0=graph is valid, 1=redraw graph


DEFC grfDBFlags = 4 
DEFC grfDot = 0 ; 0=line, 1=dot

DEFC grfSimul = 1 ; 0=sequential, 1=simultaneous

DEFC grfGrid = 2 ; 0=no grid, 1=grid

DEFC grfPolar = 3 ; 0=rectangular, 1=polar coordinates

DEFC grfNoCoord = 4 ; 0=display coordinates, 1=off

DEFC grfNoAxis = 5 ; 0=axis, 1=no axis

DEFC grfLabel = 6 ; 0=off, 1=axis label


DEFC textFlags = 5 ;Text output flags

DEFC textEraseBelow = 1 ; 1=erase line below small char

DEFC textScrolled = 2 ; 1=screen scrolled

DEFC textInverse = 3 ; 1=display inverse bit-map

DEFC textInsMode = 4 ; 0=overstrike, 1=insert mode


DEFC ParsFlag2 = 7 ;PARSER flags

DEFC numOP1 = 0 ; 1=RESULT IN OP1, 0=NO RESULT


DEFC newDispF = 8 ;Derivative mode flags

DEFC preClrForMode = 0 ; 1=HELP BLINK ON MODE SCREEN


DEFC apdFlags = 8 ;Automatic power-down

DEFC apdAble = 2 ; 1=APD enabled

DEFC apdRunning = 3 ; 1=APD clock running



DEFC web_err_mask = 60h 

DEFC onFlags = 9 ;on key flags

DEFC onRunning = 3 ; 1 = calculator is running

DEFC onInterrupt = 4 ; 1=on key interrupt request


DEFC statFlags = 9 ;statistics flags

DEFC statsValid = 6 ; 1=stats are valid

DEFC statANSDISP = 7 ; 1=display stat results



DEFC fmtFlags = 10 ;numeric format flags

DEFC fmtExponent = 0 ; 1=show exponent, 0=no exponent

DEFC fmtEng = 1 ; 1=engineering notion, 0=scientific

DEFC fmtHex = 2 ; 1=hexadecimal

DEFC fmtOct = 3 ; 1=octal

DEFC fmtBin = 4 ; 1=binary

;
DEFC numMode = 10 
DEFC fmtReal = 5 
DEFC fmtRect = 6 
DEFC fmtPolar = 7 

DEFC realMode = 5 
DEFC rectMode = 6 
DEFC polarMode = 7 
;					;   if Hex and Oct both = 1
;					;   then Bin=0 means >Frac
;					;	 Bin=1 means >DMS
DEFC fmtBaseMask = 00011100B ; mask to base flags

DEFC fmtBaseShift = 2 ; offset to base flags

;
;       CHECK IF THESE ARE USED BY NUMFORM,
;
;               EQU  6
;               EQU  7

DEFC fmtOverride = 11 ;copy of fmtFlags with conversion override


DEFC fmtEditFlags = 12 ;numeric editing flags

DEFC fmtEdit = 0 ; 1=format number for editing


DEFC curFlags = 12 ;Cursor

DEFC curAble = 2 ; 1=cursor flash is enabled

DEFC curOn = 3 ; 1=cursor is showing

DEFC curLock = 4 ; 1=cursor is locked off


DEFC appFlags = 13 ;application flags

DEFC appWantIntrpt = 0 ; 1=want ON key interrupts

DEFC appTextSave = 1 ; 1=save characters in textShadow

DEFC appAutoScroll = 2 ; 1=auto-scroll text on last line

DEFC appMenus = 3 ; 1=process keys that bring up menus

					; 0=check Lock menu flag
DEFC appLockMenus = 4 ; 1=ignore menu keys

					; 0=switch to home screen and bring up menu
DEFC appCurGraphic = 5 ; 1=graphic cursor

DEFC appCurWord = 6 ; 1=text cursor covers entire word

DEFC appExit = 7 ; 1=application handles [EXIT] key itself


DEFC appWantIntrptF = 1<<appWantIntrpt 
DEFC appTextSaveF = 1<<appTextSave 
DEFC appAutoScrollF = 1<<appAutoScroll 
DEFC appMenusF = 1<<appMenus 
DEFC appLockMenusF = 1<<appLockMenus 
DEFC appCurGraphicF = 1<<appCurGraphic 
DEFC appCurWordF = 1<<appCurWord 
DEFC appExitF = 1<<appExit 


DEFC seqFlags = 15 ; Sequential Graph flags

DEFC webMode = 0 ; 0 = NORMAL SEQ MODE, 1 = WEB MODE

DEFC webVert = 1 ;

DEFC sequv = 2 ; U vs V

DEFC seqvw = 3 ; V vs W

DEFC sequw = 4 ; U vs W



DEFC promptFlags = 17 ;prompt line flags

DEFC promptEdit = 0 ; 1=editing in prompt buffer


DEFC indicFlags = 18 ;Indicator flags

DEFC indicRun = 0 ; 1=run indicator ON

DEFC indicInUse = 1 ; indicator save area in use=1, free=0

DEFC indicOnly = 2 ; interrupt handler only checks run indicator


DEFC shiftFlags = 18 ;[2nd] and [ALPHA] flags

DEFC shift2nd = 3 ; 1=[2nd] has been pressed

DEFC shiftAlpha = 4 ; 1=[ALPHA] has been pressed

DEFC shiftLwrAlph = 5 ; 1=lower case, 0=upper case

DEFC shiftALock = 6 ; 1=alpha lock has been pressed

DEFC shiftKeepAlph = 7 ; 1=cannot cancel alpha shift



DEFC tblFlags = 19 ;table flags.

DEFC autoFill = 4 ; 1=prompt, 0=fillAuto

DEFC autoCalc = 5 ; 1=prompt, 0=CalcAuto

DEFC reTable = 6 ; 0=table is ok, 1=must recompute table.


DEFC sGrFlags = 20 
DEFC grfSplit = 0 ; 1=Split Graph, 0=Normal

DEFC vertSplit = 1 ; 1=Vertical (left-right) Split

DEFC grfSChanged = 2 ; 1=Graph just changed Split <-> normal

DEFC grfSplitOverride = 3 ; 1 = ignore graph split flag if set

DEFC write_on_graph = 4 ; 1 = TEXT OR EQU WRITING TO GRAPH SCREEN

DEFC g_style_active = 5 ; 1 = GRAPH STYLES ARE ENABLED, USE THEM

DEFC cmp_mod_box = 6 ; 1 = DOING MOD BOX PLOT COMPUTATION

DEFC textWrite = 7 
;

DEFC newIndicFlags = 21 
DEFC extraIndic = 0 
DEFC saIndic = 1 

DEFC newFlags2 = 22 
DEFC noRestores = 5 

DEFC smartFlags = 23 
;
;----------------------------------------------------------------------
; Note: Fix these Equates if smartFlags are moved                            
;----------------------------------------------------------------------
;
DEFC smarter_mask = 3 
DEFC smarter_test = 1 
DEFC smartGraph = 0 
DEFC smartGraph_inv = 1 

DEFC more_Flags = 26 

DEFC No_Del_Stat = 2 
;----------------------------------------------------------------------
;           Available for ASM programming
;----------------------------------------------------------------------

DEFC asm_Flag1 = 33 ; ASM CODING

DEFC asm_Flag2 = 34 ; ASM CODING

DEFC asm_Flag3 = 35 ; ASM CODING


;----------------------------------------------------------------------
;
DEFC getSendFlg = 36 
DEFC comFailed = 1 ; 1 = Get/Send Communication Failed

;
DEFC appLwrCaseFlag = 36 
DEFC lwrCaseActive = 3 
;
DEFC apiFlg3 = 42 
;
DEFC apiFlg4 = 43 
DEFC fullScrnDraw = 2 ; DRAW INTO LAST ROW/COL OF SCREEN


DEFC groupFlags = 38 
DEFC inGroup = 1 ;1 = IN GROUP CONTEXT



DEFC xapFlag0 = 46 ; external app flags

DEFC xapFlag1 = 47 
DEFC xapFlag2 = 48 
DEFC xapFlag3 = 49 

DEFC fontFlags = 50 
DEFC fracDrawLFont = 2 
DEFC fracTallLFont = 3 
DEFC customFont = 7 

DEFC plotFlag3 = 60 
DEFC bufferOnly = 0 
DEFC useFastCirc = 4 

;
DEFC varTypeMask = 1FH 
DEFC varGraphRef = 6 

;
;======================================================================
;           Character Font equates  
;======================================================================
;
; Large font equates
;
DEFC LrecurN = 001h 
DEFC LrecurU = 002h 
DEFC LrecurV = 003h 
DEFC LrecurW = 004h 
DEFC Lconvert = 005h 
DEFC LsqUp = 006h 
DEFC LsqDown = 007h 
DEFC Lintegral = 008h 
DEFC Lcross = 009h 
DEFC LboxIcon = 00Ah 
DEFC LcrossIcon = 00Bh 
DEFC LdotIcon = 00Ch 
DEFC LsubT = 00Dh ;small capital T for parametric mode.

DEFC LcubeR = 00Eh ;slightly different 3 for cubed root.

DEFC LhexF = 00Fh 
DEFC Lroot = 010h 
DEFC Linverse = 011h 
DEFC Lsquare = 012h 
DEFC Langle = 013h 
DEFC Ldegree = 014h 
DEFC Lradian = 015h 
DEFC Ltranspose = 016h 
DEFC LLE = 017h 
DEFC LNE = 018h 
DEFC LGE = 019h 
DEFC Lneg = 01Ah 
DEFC Lexponent = 01Bh 
DEFC Lstore = 01Ch 
DEFC Lten = 01Dh 
DEFC LupArrow = 01Eh 
DEFC LdownArrow = 01Fh 
DEFC Lspace = 020h 
DEFC Lexclam = 021h 
DEFC Lquote = 022h 
DEFC Lpound = 023h 
DEFC Lfourth = 024h 
DEFC Lpercent = 025h 
DEFC Lampersand = 026h 
DEFC Lapostrophe = 027h 
DEFC LlParen = 028h 
DEFC LrParen = 029h 
DEFC Lasterisk = 02Ah 
DEFC LplusSign = 02Bh 
DEFC Lcomma = 02Ch 
DEFC Ldash = 02Dh 
DEFC Lperiod = 02Eh 
DEFC Lslash = 02Fh 
DEFC L0 = 030h 
DEFC L1 = 031h 
DEFC L2 = 032h 
DEFC L3 = 033h 
DEFC L4 = 034h 
DEFC L5 = 035h 
DEFC L6 = 036h 
DEFC L7 = 037h 
DEFC L8 = 038h 
DEFC L9 = 039h 
DEFC Lcolon = 03Ah 
DEFC Lsemicolon = 03Bh 
DEFC LLT = 03Ch 
DEFC LEQ = 03Dh 
DEFC LGT = 03Eh 
DEFC Lquestion = 03Fh 
DEFC LatSign = 040h 
DEFC LcapA = 041h 
DEFC LcapB = 042h 
DEFC LcapC = 043h 
DEFC LcapD = 044h 
DEFC LcapE = 045h 
DEFC LcapF = 046h 
DEFC LcapG = 047h 
DEFC LcapH = 048h 
DEFC LcapI = 049h 
DEFC LcapJ = 04Ah 
DEFC LcapK = 04Bh 
DEFC LcapL = 04Ch 
DEFC LcapM = 04Dh 
DEFC LcapN = 04Eh 
DEFC LcapO = 04Fh 
DEFC LcapP = 050h 
DEFC LcapQ = 051h 
DEFC LcapR = 052h 
DEFC LcapS = 053h 
DEFC LcapT = 054h 
DEFC LcapU = 055h 
DEFC LcapV = 056h 
DEFC LcapW = 057h 
DEFC LcapX = 058h 
DEFC LcapY = 059h 
DEFC LcapZ = 05Ah 
DEFC Ltheta = 05Bh 
DEFC Lbackslash = 05Ch 
DEFC LrBrack = 05Dh 
DEFC Lcaret = 05Eh 
DEFC Lunderscore = 05Fh 
DEFC Lbackquote = 060h 
DEFC La = 061h 
DEFC Lb = 062h 
DEFC Lc = 063h 
DEFC Ld = 064h 
DEFC Le = 065h 
DEFC Lf = 066h 
DEFC Lg = 067h 
DEFC Lh = 068h 
DEFC Li = 069h 
DEFC Lj = 06Ah 
DEFC Lk = 06Bh 
DEFC Ll = 06Ch 
DEFC Lm = 06Dh 
DEFC Ln = 06Eh 
DEFC Lo = 06Fh 
DEFC Lp = 070h 
DEFC Lq = 071h 
DEFC Lr = 072h 
DEFC Ls = 073h 
DEFC Lt = 074h 
DEFC Lu = 075h 
DEFC Lv = 076h 
DEFC Lw = 077h 
DEFC Lx = 078h 
DEFC Ly = 079h 
DEFC Lz = 07Ah 
DEFC LlBrace = 07Bh 
DEFC Lbar = 07Ch 
DEFC LrBrace = 07Dh 
DEFC Ltilde = 07Eh 
DEFC LinvEQ = 07Fh 
DEFC Lsub0 = 080h 
DEFC Lsub1 = 081h 
DEFC Lsub2 = 082h 
DEFC Lsub3 = 083h 
DEFC Lsub4 = 084h 
DEFC Lsub5 = 085h 
DEFC Lsub6 = 086h 
DEFC Lsub7 = 087h 
DEFC Lsub8 = 088h 
DEFC Lsub9 = 089h 
DEFC LcapAAcute = 08Ah 
DEFC LcapAGrave = 08Bh 
DEFC LcapACaret = 08Ch 
DEFC LcapADier = 08Dh 
DEFC LaAcute = 08Eh 
DEFC LaGrave = 08Fh 
DEFC LaCaret = 090h 
DEFC LaDier = 091h 
DEFC LcapEAcute = 092h 
DEFC LcapEGrave = 093h 
DEFC LcapECaret = 094h 
DEFC LcapEDier = 095h 
DEFC LeAcute = 096h 
DEFC LeGrave = 097h 
DEFC LeCaret = 098h 
DEFC LeDier = 099h 
DEFC LcapIAcute = 09Ah 
DEFC LcapIGrave = 09Bh 
DEFC LcapICaret = 09Ch 
DEFC LcapIDier = 09Dh 
DEFC LiAcute = 09Eh 
DEFC LiGrave = 09Fh 
DEFC LiCaret = 0A0h 
DEFC LiDier = 0A1h 
DEFC LcapOAcute = 0A2h 
DEFC LcapOGrave = 0A3h 
DEFC LcapOCaret = 0A4h 
DEFC LcapODier = 0A5h 
DEFC LoAcute = 0A6h 
DEFC LoGrave = 0A7h 
DEFC LoCaret = 0A8h 
DEFC LoDier = 0A9h 
DEFC LcapUAcute = 0AAh 
DEFC LcapUGrave = 0ABh 
DEFC LcapUCaret = 0ACh 
DEFC LcapUDier = 0ADh 
DEFC LuAcute = 0AEh 
DEFC LuGrave = 0AFh 
DEFC LuCaret = 0B0h 
DEFC LuDier = 0B1h 
DEFC LcapCCed = 0B2h 
DEFC LcCed = 0B3h 
DEFC LcapNTilde = 0B4h 
DEFC LnTilde = 0B5h 
DEFC Laccent = 0B6h 
DEFC Lgrave = 0B7h 
DEFC Ldieresis = 0B8h 
DEFC LquesDown = 0B9h 
DEFC LexclamDown = 0BAh 
DEFC Lalpha = 0BBh 
DEFC Lbeta = 0BCh 
DEFC Lgamma = 0BDh 
DEFC LcapDelta = 0BEh 
DEFC Ldelta = 0BFh 
DEFC Lepsilon = 0C0h 
DEFC LlBrack = 0C1h 
DEFC Llambda = 0C2h 
DEFC Lmu = 0C3h 
DEFC Lpi = 0C4h 
DEFC Lrho = 0C5h 
DEFC LcapSigma = 0C6h 
DEFC Lsigma = 0C7h 
DEFC Ltau = 0C8h 
DEFC Lphi = 0C9h 
DEFC LcapOmega = 0CAh 
DEFC LxMean = 0CBh 
DEFC LyMean = 0CCh 
DEFC LsupX = 0CDh 
DEFC Lellipsis = 0CEh 
DEFC Lleft = 0CFh 
DEFC Lblock = 0D0h 
DEFC Lper = 0D1h 
DEFC Lhyphen = 0D2h 
DEFC Larea = 0D3h 
DEFC Ltemp = 0D4h 
DEFC Lcube = 0D5h 
DEFC Lenter = 0D6h 
DEFC LimagI = 0D7h 
DEFC Lphat = 0D8h 
DEFC Lchi = 0D9h 
DEFC LstatF = 0DAh 
DEFC Llne = 0DBh 
DEFC LlistL = 0DCh 
DEFC LfinanN = 0DDh 
DEFC L2_r_paren = 0DEh 
DEFC LblockArrow = 0DFh 
DEFC LcurO = 0E0h 
DEFC LcurO2 = 0E1h 
DEFC LcurOcapA = 0E2h 
DEFC LcurOa = 0E3h 
DEFC LcurI = 0E4h 
DEFC LcurI2 = 0E5h 
DEFC LcurIcapA = 0E6h 
DEFC LcurIa = 0E7h 
DEFC LGline = 0E8h ; = 0

DEFC LGthick = 0E9h ; = 1

DEFC LGabove = 0EAh ; = 2

DEFC LGbelow = 0EBh ; = 3

DEFC LGpath = 0ECh ; = 4

DEFC LGanimate = 0EDh ; = 5

DEFC LGdot = 0EEh ; = 6

DEFC LUpBlk = 0EFh ;Up arrow and Block in solver

DEFC LDnBlk = 0F0h ;Down arrow and Block in solver

DEFC LcurFull = 0F1h ;note: must be last char (PutMap checks)


;Small font equates
;
DEFC SrecurN = 001h 
DEFC SrecurU = 002h 
DEFC SrecurV = 003h 
DEFC SrecurW = 004h 
DEFC Sconvert = 005h 
DEFC SFourSpaces = 006h 
DEFC SsqDown = 007h 
DEFC Sintegral = 008h 
DEFC Scross = 009h 
DEFC SboxIcon = 00Ah 
DEFC ScrossIcon = 00Bh 
DEFC SdotIcon = 00Ch 
DEFC SsubT = 00Dh 
DEFC ScubeR = 00Eh 
DEFC ShexF = 00Fh 
DEFC Sroot = 010h 
DEFC Sinverse = 011h 
DEFC Ssquare = 012h 
DEFC Sangle = 013h 
DEFC Sdegree = 014h 
DEFC Sradian = 015h 
DEFC Stranspose = 016h 
DEFC SLE = 017h 
DEFC SNE = 018h 
DEFC SGE = 019h 
DEFC Sneg = 01Ah 
DEFC Sexponent = 01Bh 
DEFC Sstore = 01Ch 
DEFC Sten = 01Dh 
DEFC SupArrow = 01Eh 
DEFC SdownArrow = 01Fh 
DEFC Sspace = 020h 
DEFC Sexclam = 021h 
DEFC Squote = 022h 
DEFC Spound = 023h 
DEFC Sdollar = 024h 
DEFC Spercent = 025h 
DEFC Sampersand = 026h 
DEFC Sapostrophe = 027h 
DEFC SlParen = 028h 
DEFC SrParen = 029h 
DEFC Sasterisk = 02Ah 
DEFC SplusSign = 02Bh 
DEFC Scomma = 02Ch 
DEFC Sdash = 02Dh 
DEFC Speriod = 02Eh 
DEFC Sslash = 02Fh 
DEFC S0 = 030h 
DEFC S1 = 031h 
DEFC S2 = 032h 
DEFC S3 = 033h 
DEFC S4 = 034h 
DEFC S5 = 035h 
DEFC S6 = 036h 
DEFC S7 = 037h 
DEFC S8 = 038h 
DEFC S9 = 039h 
DEFC Scolon = 03Ah 
DEFC Ssemicolon = 03Bh 
DEFC SLT = 03Ch 
DEFC SEQ = 03Dh 
DEFC SGT = 03Eh 
DEFC Squestion = 03Fh 
DEFC SatSign = 040h 
DEFC ScapA = 041h 
DEFC ScapB = 042h 
DEFC ScapC = 043h 
DEFC ScapD = 044h 
DEFC ScapE = 045h 
DEFC ScapF = 046h 
DEFC ScapG = 047h 
DEFC ScapH = 048h 
DEFC ScapI = 049h 
DEFC ScapJ = 04Ah 
DEFC ScapK = 04Bh 
DEFC ScapL = 04Ch 
DEFC ScapM = 04Dh 
DEFC ScapN = 04Eh 
DEFC ScapO = 04Fh 
DEFC ScapP = 050h 
DEFC ScapQ = 051h 
DEFC ScapR = 052h 
DEFC ScapS = 053h 
DEFC ScapT = 054h 
DEFC ScapU = 055h 
DEFC ScapV = 056h 
DEFC ScapW = 057h 
DEFC ScapX = 058h 
DEFC ScapY = 059h 
DEFC ScapZ = 05Ah 
DEFC Stheta = 05Bh 
DEFC Sbackslash = 05Ch 
DEFC SrBrack = 05Dh 
DEFC Scaret = 05Eh 
DEFC Sunderscore = 05Fh 
DEFC Sbackquote = 060h 
DEFC SmallA = 061h 
DEFC SmallB = 062h 
DEFC SmallC = 063h 
DEFC SmallD = 064h 
DEFC SmallE = 065h 
DEFC SmallF = 066h 
DEFC SmallG = 067h 
DEFC SmallH = 068h 
DEFC SmallI = 069h 
DEFC SmallJ = 06Ah 
DEFC SmallK = 06Bh 
DEFC SmallL = 06Ch 
DEFC SmallM = 06Dh 
DEFC SmallN = 06Eh 
DEFC SmallO = 06Fh 
DEFC SmallP = 070h 
DEFC SmallQ = 071h 
DEFC SmallR = 072h 
DEFC SmallS = 073h 
DEFC SmallT = 074h 
DEFC SmallU = 075h 
DEFC SmallV = 076h 
DEFC SmallW = 077h 
DEFC SmallX = 078h 
DEFC SmallY = 079h 
DEFC SmallZ = 07Ah 
DEFC SlBrace = 07Bh 
DEFC Sbar = 07Ch 
DEFC SrBrace = 07Dh 
DEFC Stilde = 07Eh 
DEFC SinvEQ = 07Fh 
DEFC Ssub0 = 080h 
DEFC Ssub1 = 081h 
DEFC Ssub2 = 082h 
DEFC Ssub3 = 083h 
DEFC Ssub4 = 084h 
DEFC Ssub5 = 085h 
DEFC Ssub6 = 086h 
DEFC Ssub7 = 087h 
DEFC Ssub8 = 088h 
DEFC Ssub9 = 089h 
DEFC ScapAAcute = 08Ah 
DEFC ScapAGrave = 08Bh 
DEFC ScapACaret = 08Ch 
DEFC ScapADier = 08Dh 
DEFC SaAcute = 08Eh 
DEFC SaGrave = 08Fh 
DEFC SaCaret = 090h 
DEFC SaDier = 091h 
DEFC ScapEGrave = 092h 
DEFC ScapEAcute = 093h 
DEFC ScapECaret = 094h 
DEFC ScapEDier = 095h 
DEFC SeAcute = 096h 
DEFC SeGrave = 097h 
DEFC SeCaret = 098h 
DEFC SeDier = 099h 
DEFC ScapIAcute = 09Ah 
DEFC ScapIGrave = 09Bh 
DEFC ScapICaret = 09Ch 
DEFC ScapIDier = 09Dh 
DEFC SiAcute = 09Eh 
DEFC SiGrave = 09Fh 
DEFC SiCaret = 0A0h 
DEFC SiDier = 0A1h 
DEFC ScapOAcute = 0A2h 
DEFC ScapOGrave = 0A3h 
DEFC ScapOCaret = 0A4h 
DEFC ScapODier = 0A5h 
DEFC SoAcute = 0A6h 
DEFC SoGrave = 0A7h 
DEFC SoCaret = 0A8h 
DEFC SoDier = 0A9h 
DEFC ScapUAcute = 0AAh 
DEFC ScapUGrave = 0ABh 
DEFC ScapUCaret = 0ACh 
DEFC ScapUDier = 0ADh 
DEFC SuAcute = 0AEh 
DEFC SuGrave = 0AFh 
DEFC SuCaret = 0B0h 
DEFC SuDier = 0B1h 
DEFC ScapCCed = 0B2h 
DEFC ScCed = 0B3h 
DEFC ScapNTilde = 0B4h 
DEFC SnTilde = 0B5h 
DEFC Saccent = 0B6h 
DEFC Sgrave = 0B7h 
DEFC Sdieresis = 0B8h 
DEFC SquesDown = 0B9h 
DEFC SexclamDown = 0BAh 
DEFC Salpha = 0BBh 
DEFC Sbeta = 0BCh 
DEFC Sgamma = 0BDh 
DEFC ScapDelta = 0BEh 
DEFC Sdelta = 0BFh 
DEFC Sepsilon = 0C0h 
DEFC SlBrack = 0C1h 
DEFC Slambda = 0C2h 
DEFC Smu = 0C3h 
DEFC Spi = 0C4h 
DEFC Srho = 0C5h 
DEFC ScapSigma = 0C6h 
DEFC Ssigma = 0C7h 
DEFC Stau = 0C8h 
DEFC Sphi = 0C9h 
DEFC ScapOmega = 0CAh 
DEFC SxMean = 0CBh 
DEFC SyMean = 0CCh 
DEFC SsupX = 0CDh 
DEFC Sellipsis = 0CEh 
DEFC Sleft = 0CFh 
DEFC Sblock = 0D0h 
DEFC Sper = 0D1h 
DEFC Shyphen = 0D2h 
DEFC Sarea = 0D3h 
DEFC Stemp = 0D4h 
DEFC Scube = 0D5h 
DEFC Senter = 0D6h 
DEFC SimagI = 0D7h 
DEFC Sphat = 0D8h 
DEFC Schi = 0D9h 
DEFC SstatF = 0DAh 
DEFC Slne = 0DBh 
DEFC SlistL = 0DCh 
DEFC SfinanN = 0DDh 
DEFC S2_r_paren = 0DEh 
DEFC SnarrowCapE = 0DFh 
DEFC SListLock = 0E0h 
DEFC Sscatter1 = 0E1h 
DEFC Sscatter2 = 0E2h 
DEFC Sxyline1 = 0E3h 
DEFC Sxyline2 = 0E4h 
DEFC Sboxplot1 = 0E5h 
DEFC Sboxplot2 = 0E6h 
DEFC Shist1 = 0E7h 
DEFC Shist2 = 0E8h 
DEFC SmodBox1 = 0E9h 
DEFC SmodBox2 = 0EAh 
DEFC Snormal1 = 0EBh 
DEFC Snormal2 = 0ECh 
;
;======================================================================
;           Keypress Equates
;======================================================================
;           Keyboard key names
;
;
DEFC kRight = 001h 
DEFC kLeft = 002h 
DEFC kUp = 003h 
DEFC kDown = 004h 
DEFC kEnter = 005h 
DEFC kAlphaEnter = 006h 
DEFC kAlphaUp = 007h 
DEFC kAlphaDown = 008h 
DEFC kClear = 009h 
DEFC kDel = 00Ah 
DEFC kIns = 00Bh 
DEFC kRecall = 00Ch 
DEFC kLastEnt = 00Dh 
DEFC kBOL = 00Eh 
DEFC kEOL = 00Fh 
;
DEFC kSelAll = 010h 
DEFC kUnselAll = 011h 
DEFC kLtoTI82 = 012h 
DEFC kBackup = 013h 
DEFC kRecieve = 014h 
DEFC kLnkQuit = 015h 
DEFC kTrans = 016h 
DEFC kRename = 017h 
DEFC kOverw = 018h 
DEFC kOmit = 019h 
DEFC kCont = 01Ah 
DEFC kSendID = 01Bh 
DEFC kSendSW = 01Ch 
DEFC kYes = 01Dh 
DEFC kNoWay = 01Eh 
DEFC kvSendType = 01Fh 
DEFC kOverWAll = 020h 
;
DEFC kNo = 025h 
DEFC kKReset = 026h 
DEFC kApp = 027h 
;
DEFC kDoug = 028h 
DEFC kListflag = 029h 
DEFC menuStart = 02Bh 
;
DEFC kAreYouSure = 02Bh 
DEFC kAppsMenu = 02Ch 
DEFC kPrgm = 02Dh 
DEFC kZoom = 02Eh 
DEFC kDraw = 02Fh 
DEFC kSPlot = 030h 
DEFC kStat = 031h 
DEFC kMath = 032h 
DEFC kTest = 033h 
DEFC kChar = 034h 
DEFC kVars = 035h 
DEFC kMem = 036h 
DEFC kMatrix = 037h 
DEFC kDist = 038h 
DEFC kAngle = 039h 
DEFC kList = 03Ah 
DEFC kCalc = 03Bh 
DEFC kFin = 03Ch 
;
DEFC menuEnd = kFin 
;
DEFC kCatalog = 03Eh 
DEFC kInputDone = 03Fh 
DEFC kOff = kInputDone 
;
DEFC kQuit = 040h 
DEFC appStart = kQuit 

;
DEFC kLinkIO = 041h 
DEFC kMatrixEd = 042h 
DEFC kStatEd = 043h 
DEFC kGraph = 044h 
DEFC kMode = 045h 
DEFC kPrgmEd = 046h ; PROGRAM EDIT

DEFC kPrgmCr = 047h ; PROGRAM CREATE

DEFC kWindow = 048h ; RANGE EDITOR

DEFC kYequ = 049h ; EQUATION EDITOR

DEFC kTable = 04Ah ; TABLE EDITOR

DEFC kTblSet = 04Bh ; TABLE SET

DEFC kChkRAM = 04Ch ; CHECK RAM

DEFC kDelMem = 04Dh ; DELETE MEM

DEFC kResetMem = 04Eh ; RESET MEM

DEFC kResetDef = 04Fh ; RESET DEFAULT

DEFC kPrgmInput = 050h ; PROGRAM INPUT

DEFC kZFactEd = 051h ; ZOOM FACTOR EDITOR

DEFC kError = 052h ; ERROR

DEFC kSolveTVM = 053h ; TVM SOLVER

DEFC kSolveRoot = 054h ; SOLVE EDITOR

DEFC kStatP = 055h ; stat plot

DEFC kInfStat = 056h ; Inferential Statistic

DEFC kFormat = 057h ; FORMAT

DEFC kExtApps = 058h ; External Applications.     NEW

DEFC kNewApps = 059h ; New Apps for Cerberus.

;
DEFC append = kNewApps 
;
DEFC echoStart1 = 05Ah 
;
DEFC kTrace = 05Ah 
DEFC kZFit = 05Bh 
DEFC kZIn = 05Ch 
DEFC kZOut = 05Dh 
DEFC kZPrev = 05Eh 
DEFC kBox = 05Fh 
DEFC kDecml = 060h 
DEFC kSetZm = 061h 
DEFC kSquar = 062h 
DEFC kStd = 063h 
DEFC kTrig = 064h 
DEFC kUsrZm = 065h 
DEFC kZSto = 066h 
DEFC kZInt = 067h 
DEFC kZStat = 068h 
;
DEFC echoStart2 = 069h 
;
DEFC kSelect = 069h 
DEFC kCircl = 06Ah 
DEFC kClDrw = 06Bh 
DEFC kLine = 06Ch 
DEFC kPen = 06Dh 
DEFC kPtChg = 06Eh 
DEFC kPtOff = 06Fh 
DEFC kPtOn = 070h 
DEFC kVert = 071h 
DEFC kHoriz = 072h 
DEFC kText = 073h 
DEFC kTanLn = 074h 
;
DEFC kEval = 075h 
DEFC kInters = 076h 
DEFC kDYDX = 077h 
DEFC kFnIntg = 078h 
DEFC kRootG = 079h 
DEFC kDYDT = 07Ah 
DEFC kDXDT = 07Bh 
DEFC kDRDo = 07Ch 
DEFC KGFMin = 07Dh 
DEFC KGFMax = 07Eh 
;
;
DEFC EchoStart = 07Fh 
;
DEFC kListName = 07Fh 
DEFC kAdd = 080h 
DEFC kSub = 081h 
DEFC kMul = 082h 
DEFC kDiv = 083h 
DEFC kExpon = 084h 
DEFC kLParen = 085h 
DEFC kRParen = 086h 
DEFC kLBrack = 087h 
DEFC kRBrack = 088h 
DEFC kShade = 089h 
DEFC kStore = 08Ah 
DEFC kComma = 08Bh 
DEFC kChs = 08Ch 
DEFC kDecPnt = 08Dh 
DEFC k0 = 08Eh 
DEFC k1 = 08Fh 
DEFC k2 = 090h 
DEFC k3 = 091h 
DEFC k4 = 092h 
DEFC k5 = 093h 
DEFC k6 = 094h 
DEFC k7 = 095h 
DEFC k8 = 096h 
DEFC k9 = 097h 
DEFC kEE = 098h 
DEFC kSpace = 099h 
DEFC kCapA = 09Ah 
DEFC kCapB = 09Bh 
DEFC kCapC = 09Ch 
DEFC kCapD = 09Dh 
DEFC kCapE = 09Eh 
DEFC kCapF = 09Fh 
DEFC kCapG = 0A0h 
DEFC kCapH = 0A1h 
DEFC kCapI = 0A2h 
DEFC kCapJ = 0A3h 
DEFC kCapK = 0A4h 
DEFC kCapL = 0A5h 
DEFC kCapM = 0A6h 
DEFC kCapN = 0A7h 
DEFC kCapO = 0A8h 
DEFC kCapP = 0A9h 
DEFC kCapQ = 0AAh 
DEFC kCapR = 0ABh 
DEFC kCapS = 0ACh 
DEFC kCapT = 0ADh 
DEFC kCapU = 0AEh 
DEFC kCapV = 0AFh 
DEFC kCapW = 0B0h 
DEFC kCapX = 0B1h 
DEFC kCapY = 0B2h 
DEFC kCapZ = 0B3h 
DEFC kVarx = 0B4h 
DEFC kPi = 0B5h 
DEFC kInv = 0B6h 
DEFC kSin = 0B7h 
DEFC kASin = 0B8h 
DEFC kCos = 0B9h 
DEFC kACos = 0BAh 
DEFC kTan = 0BBh 
DEFC kATan = 0BCh 
DEFC kSquare = 0BDh 
DEFC kSqrt = 0BEh 
DEFC kLn = 0BFh 
DEFC kExp = 0C0h 
DEFC kLog = 0C1h 
DEFC kALog = 0C2h 
DEFC kToABC = 0C3h 
;
DEFC kClrTbl = 0C4h 
;
DEFC kAns = 0C5h 
DEFC kColon = 0C6h 
;
DEFC kNDeriv = 0C7h 
DEFC kFnInt = 0C8h 
DEFC kRoot = 0C9h 
;
DEFC kQuest = 0CAh 
DEFC kQuote = 0CBh 
DEFC kTheta = 0CCh 
DEFC kIf = 0CDh 
DEFC kThen = 0CEh 
DEFC kElse = 0CFh 
DEFC kFor = 0D0h 
DEFC kWhile = 0D1h 
DEFC kRepeat = 0D2h 
DEFC kEnd = 0D3h 
DEFC kPause = 0D4h 
DEFC kLbl = 0D5h 
DEFC kGoto = 0D6h 
DEFC kISG = 0D7h 
DEFC kDSL = 0D8h 
DEFC kMenu = 0D9h 
DEFC kExec = 0DAh 
DEFC kReturn = 0DBh 
DEFC kStop = 0DCh 
DEFC kInput = 0DDh 
DEFC kPrompt = 0DEh 
DEFC kDisp = 0DFh 
DEFC kDispG = 0E0h 
DEFC kDispT = 0E1h 
DEFC kOutput = 0E2h 
DEFC kGetKey = 0E3h 
DEFC kClrHome = 0E4h 
DEFC kPrtScr = 0E5h 
DEFC kSinH = 0E6h 
DEFC kCosH = 0E7h 
DEFC kTanH = 0E8h 
DEFC kASinH = 0E9h 
DEFC kACosH = 0EAh 
DEFC kATanH = 0EBh 
DEFC kLBrace = 0ECh 
DEFC kRBrace = 0EDh 
DEFC kI = 0EEh 
DEFC kCONSTeA = 0EFh 
DEFC kPlot3 = 0F0h 
DEFC kFMin = 0F1h 
DEFC kFMax = 0F2h 
DEFC kL1A = 0F3h 
DEFC kL2A = 0F4h 
DEFC kL3A = 0F5h 
DEFC kL4A = 0F6h 
DEFC kL5A = 0F7h 
DEFC kL6A = 0F8h 
DEFC kunA = 0F9h 
DEFC kvnA = 0FAh 
DEFC kwnA = 0FBh 
;
;======================================================================
;       THIS KEY MEANS THAT IT IS A 2 BYTE KEYCODE
;       THERE ARE 2 OF THESE KEYS; BE CAREFUL WITH USAGE
;======================================================================
;
DEFC kExtendEcho2 = 0FCh 
;
;======================================================================;
;       THIS KEY MEANS THAT THE KEY PRESS IS ONE THAT ECHOS
;       INTO A BUFFER, AND IT IS A 2 BYTE KEY CODE, GO LOOK AT
;       (EXTECHO) FOR THE KEY VALUE 
;======================================================================
;
DEFC kExtendEcho = 0FEh 
;

DEFC kE1BT = 0 

DEFC kDrawInv = kE1BT 
DEFC kDrawF = kE1BT+1 
DEFC kPixelOn = kE1BT+2 
DEFC kPixelOff = kE1BT+3 
DEFC kPxlTest = kE1BT+4 
DEFC kRCGDB = kE1BT+5 
DEFC kRCPic = kE1BT+6 
DEFC kSTGDB = kE1BT+7 
DEFC kSTPic = kE1BT+8 
DEFC kAbs = kE1BT+9 
DEFC kTEqu = kE1BT+10 ; ==

DEFC kTNoteQ = kE1BT+11 ; <>

DEFC kTGT = kE1BT+12 ; >

DEFC kTGTE = kE1BT+13 ; > =

DEFC kTLT = kE1BT+14 ; <

DEFC kTLTE = kE1BT+15 ; < =


DEFC kAnd = kE1BT+16 
DEFC kOr = kE1BT+17 
DEFC kXor = kE1BT+18 
DEFC kNot = kE1BT+19 

DEFC kLR1 = kE1BT+20 

DEFC kXRoot = kE1BT+21 
DEFC kCube = kE1BT+22 
DEFC kCbRt = kE1BT+23 ; Cube ROOT

DEFC kToDec = kE1BT+24 
;
DEFC kCubicR = kE1BT+25 
DEFC kQuartR = kE1BT+26 
;
DEFC kPlot1 = kE1BT+27 
DEFC kPlot2 = kE1BT+28 
;

DEFC kRound = kE1BT+29 
DEFC kIPart = kE1BT+30 
DEFC kFPart = kE1BT+31 
DEFC kInt = kE1BT+32 

DEFC kRand = kE1BT+33 
DEFC kNPR = kE1BT+34 
DEFC kNCR = kE1BT+35 
DEFC kXFactorial = kE1BT+36 

DEFC kRad = kE1BT+37 
DEFC kDegr = kE1BT+38 ; DEGREES CONV

DEFC kAPost = kE1BT+39 
DEFC kToDMS = kE1BT+40 
DEFC kRToPo = kE1BT+41 ; R

DEFC kRToPr = kE1BT+42 
DEFC kPToRx = kE1BT+43 
DEFC kPToRy = kE1BT+44 

DEFC kRowSwap = kE1BT+45 
DEFC kRowPlus = kE1BT+46 
DEFC kTimRow = kE1BT+47 
DEFC kTRowP = kE1BT+48 

DEFC kSortA = kE1BT+49 
DEFC kSortD = kE1BT+50 
DEFC kSeq = kE1BT+51 

DEFC kMin = kE1BT+52 
DEFC kMax = kE1BT+53 
DEFC kMean = kE1BT+54 
DEFC kMedian = kE1BT+55 
DEFC kSum = kE1BT+56 
DEFC kProd = kE1BT+57 

DEFC kDet = kE1BT+58 
DEFC kTransp = kE1BT+59 
DEFC kDim = kE1BT+60 
DEFC kFill = kE1BT+61 
DEFC kIdent = kE1BT+62 
DEFC kRandm = kE1BT+63 
DEFC kAug = kE1BT+64 

DEFC kOneVar = kE1BT+65 
DEFC kTwoVar = kE1BT+66 
DEFC kLR = kE1BT+67 
DEFC kLRExp = kE1BT+68 
DEFC kLRLn = kE1BT+69 
DEFC kLRPwr = kE1BT+70 
DEFC kMedMed = kE1BT+71 
DEFC kQuad = kE1BT+72 
DEFC kClrLst = kE1BT+73 
DEFC kHist = kE1BT+74 
DEFC kxyLine = kE1BT+75 
DEFC kScatter = kE1BT+76 

DEFC kmRad = kE1BT+77 
DEFC kmDeg = kE1BT+78 
DEFC kmNormF = kE1BT+79 
DEFC kmSci = kE1BT+80 
DEFC kmEng = kE1BT+81 
DEFC kmFloat = kE1BT+82 

DEFC kFix = kE1BT+83 
DEFC kSplitOn = kE1BT+84 
DEFC kFullScreen = kE1BT+85 
DEFC kStndrd = kE1BT+86 
DEFC kParam = kE1BT+87 
DEFC kPolar = kE1BT+88 
DEFC kSeqG = kE1BT+89 
DEFC kAFillOn = kE1BT+90 
DEFC kAFillOff = kE1BT+91 
DEFC kACalcOn = kE1BT+92 
DEFC kACalcOff = kE1BT+93 
DEFC kFNOn = kE1BT+94 
DEFC kFNOff = kE1BT+95 

DEFC kPlotsOn = kE1BT+96 
DEFC kPlotsOff = kE1BT+97 

DEFC kPixelChg = kE1BT+98 

DEFC kSendMBL = kE1BT+99 
DEFC kRecvMBL = kE1BT+100 

DEFC kBoxPlot = kE1BT+101 
DEFC kBoxIcon = kE1BT+102 
DEFC kCrossIcon = kE1BT+103 
DEFC kDotIcon = kE1BT+104 

DEFC kE2BT = kE1BT+105 

DEFC kSeqential = kE2BT 
DEFC kSimulG = kE2BT+1 
DEFC kPolarG = kE2BT+2 
DEFC kRectG = kE2BT+3 
DEFC kCoordOn = kE2BT+4 
DEFC kCoordOff = kE2BT+5 
DEFC kDrawLine = kE2BT+6 
DEFC kDrawDot = kE2BT+7 
DEFC kAxisOn = kE2BT+8 
DEFC kAxisOff = kE2BT+9 
DEFC kGridOn = kE2BT+10 
DEFC kGridOff = kE2BT+11 
DEFC kLblOn = kE2BT+12 
DEFC kLblOff = kE2BT+13 

DEFC kL1 = kE2BT+14 
DEFC kL2 = kE2BT+15 
DEFC kL3 = kE2BT+16 
DEFC kL4 = kE2BT+17 
DEFC kL5 = kE2BT+18 
DEFC kL6 = kE2BT+19 

;
;======================================================================
;           These keys are layed on top of existing keys to
;           enable localization in the inferential stats editor
;======================================================================
;
DEFC kinfData = kL1 
DEFC kinfStats = kL1+1 
DEFC kinfYes = kL1+2 
DEFC kinfNo = kL1+3 
DEFC kinfCalc = kL1+4 
DEFC kinfDraw = kL1+5 
DEFC kinfAlt1ne = kL1+6 
DEFC kinfAlt1lt = kL1+7 
DEFC kinfAlt1gt = kL1+8 
DEFC kinfAlt2ne = kL1+9 
DEFC kinfAlt2lt = kL1+10 
DEFC kinfAlt2gt = kL1+11 
DEFC kinfAlt3ne = kL1+12 
DEFC kinfAlt3lt = kL1+13 
DEFC kinfAlt3gt = kL1+14 
DEFC kinfAlt4ne = kL1+15 
DEFC kinfAlt4lt = kL1+16 
DEFC kinfAlt4gt = kL1+17 
DEFC kinfAlt5ne = kL1+18 
DEFC kinfAlt5lt = kL1+19 
DEFC kinfAlt5gt = kL1+20 
DEFC kinfAlt6ne = kL1+21 
DEFC kinfAlt6lt = kL1+22 
DEFC kinfAlt6gt = kL1+23 
;
;
DEFC kMatA = kE2BT+20 
DEFC kMatB = kE2BT+21 
DEFC kMatC = kE2BT+22 
DEFC kMatD = kE2BT+23 
DEFC kMatE = kE2BT+24 

DEFC kXmin = kE2BT+25 
DEFC kXmax = kE2BT+26 
DEFC kXscl = kE2BT+27 
DEFC kYmin = kE2BT+28 
DEFC kYmax = kE2BT+29 
DEFC kYscl = kE2BT+30 
DEFC kTmin = kE2BT+31 
DEFC kTmax = kE2BT+32 
DEFC kTStep = kE2BT+33 
DEFC kOmin = kE2BT+34 
DEFC kOmax = kE2BT+35 
DEFC kOStep = kE2BT+36 
DEFC ku0 = kE2BT+37 
DEFC kv0 = kE2BT+38 
DEFC knMin = kE2BT+39 
DEFC knMax = kE2BT+40 
DEFC kDeltaY = kE2BT+41 
DEFC kDeltaX = kE2BT+42 

DEFC kZXmin = kE2BT+43 
DEFC kZXmax = kE2BT+44 
DEFC kZXscl = kE2BT+45 
DEFC kZYmin = kE2BT+46 
DEFC kZYmax = kE2BT+47 
DEFC kZYscl = kE2BT+48 
DEFC kZTmin = kE2BT+49 
DEFC kZTmax = kE2BT+50 
DEFC kZTStep = kE2BT+51 
DEFC kZOmin = kE2BT+52 
DEFC kZOmax = kE2BT+53 
DEFC kZOStep = kE2BT+54 
DEFC kZu0 = kE2BT+55 
DEFC kZv0 = kE2BT+56 
DEFC kZnMin = kE2BT+57 
DEFC kZnMax = kE2BT+58 

DEFC kDelLast = kE2BT+59 
DEFC kSinReg = kE2BT+60 
DEFC kConstE = kE2BT+61 

DEFC kPic1 = kE2BT+62 
DEFC kPic2 = kE2BT+63 
DEFC kPic3 = kE2BT+64 

DEFC kDelVar = kE2BT+65 
DEFC kGetCalc = kE2BT+66 
DEFC kRealM = kE2BT+67 
DEFC kPolarM = kE2BT+68 
DEFC kRectM = kE2BT+69 
DEFC kuv = kE2BT+70 ; U vs V

DEFC kvw = kE2BT+71 ; V vs W

DEFC kuw = kE2BT+72 ; U vs W

DEFC kFinPMTend = kE2BT+73 
DEFC kFinPMTbeg = kE2BT+74 
;
DEFC kGraphStyle = kE2BT+75 
;
DEFC kExprOn = kE2BT+76 
DEFC kExprOff = kE2BT+77 
DEFC kStatA = kE2BT+78 
DEFC kStatB = kE2BT+79 
DEFC kStatC = kE2BT+80 
DEFC kCorr = kE2BT+81 
DEFC kStatD = kE2BT+82 
DEFC kStatE = kE2BT+83 
DEFC kRegEq = kE2BT+84 
DEFC kMinX = kE2BT+85 
DEFC kQ1 = kE2BT+86 
DEFC kMD = kE2BT+87 
DEFC kQ3 = kE2BT+88 
DEFC kMaxX = kE2BT+89 
DEFC kStatX1 = kE2BT+90 
DEFC kStatY1 = kE2BT+91 
DEFC kStatX2 = kE2BT+92 
DEFC kStatY2 = kE2BT+93 
DEFC kStatX3 = kE2BT+94 
DEFC kStatY3 = kE2BT+95 
DEFC kTblMin = kE2BT+96 
DEFC kTblStep = kE2BT+97 
DEFC kSetupLst = kE2BT+98 
DEFC kClrAllLst = kE2BT+99 
DEFC kLogistic = kE2BT+100 
DEFC kZTest = kE2BT+101 
DEFC kTTest = kE2BT+102 
DEFC k2SampZTest = kE2BT+103 
DEFC k2SampTTest = kE2BT+104 
DEFC k1PropZTest = kE2BT+105 
DEFC k2PropZTest = kE2BT+106 
DEFC kChiTest = kE2BT+107 
DEFC k2SampFTest = kE2BT+108 
DEFC kZIntVal = kE2BT+109 
DEFC kTIntVal = kE2BT+110 
DEFC k2SampTInt = kE2BT+111 
DEFC k2SampZInt = kE2BT+112 
DEFC k1PropZInt = kE2BT+113 
DEFC k2PropZInt = kE2BT+114 
DEFC kDNormal = kE2BT+115 
DEFC kInvNorm = kE2BT+116 
DEFC kDT = kE2BT+117 
DEFC kChi = kE2BT+118 
DEFC kDF = kE2BT+119 
DEFC kBinPDF = kE2BT+120 
DEFC kBinCDF = kE2BT+121 
DEFC kPoiPDF = kE2BT+122 
DEFC kPoiCDF = kE2BT+123 
DEFC kun = kE2BT+124 
DEFC kvn = kE2BT+125 
DEFC kwn = kE2BT+126 
DEFC kRecn = kE2BT+127 
DEFC kPlotStart = kE2BT+128 
DEFC kZPlotStart = kE2BT+129 ; recursion n

DEFC kXFact = kE2BT+130 ; PlotStart

DEFC kYFact = kE2BT+131 ; ZPlotStart

DEFC kANOVA = kE2BT+132 ; XFact

DEFC kMaxY = kE2BT+133 ; YFact

DEFC kWebOn = kE2BT+134 ; MinY

DEFC kWebOff = kE2BT+135 ; MaxY

DEFC kTblInput = kE2BT+136 ; WEB ON

DEFC kGeoPDF = kE2BT+137 ; WEB OFF

DEFC kGeoCDF = kE2BT+138 ; WEB OFF

DEFC kShadeNorm = kE2BT+139 
DEFC kShadeT = kE2BT+140 
DEFC kShadeChi = kE2BT+141 
DEFC kShadeF = kE2BT+142 
DEFC kPlotStep = kE2BT+143 
DEFC kZPlotStep = kE2BT+144 
DEFC kLinRegtTest = kE2BT+145 
DEFC KMGT = kE2BT+146 ; VERT SPLIT

DEFC kSelectA = kE2BT+147 
DEFC kZFitA = kE2BT+148 
DEFC kE2BT_End = kZFitA 
;
;
;======================================================================
;           More 2 Byte Keys 
;======================================================================

DEFC kE2BT2 = 0 

DEFC kGDB1 = kE2BT2 
DEFC kGDB2 = kE2BT2+1 
DEFC kGDB3 = kE2BT2+2 
DEFC kY1 = kE2BT2+3 
DEFC kY2 = kE2BT2+4 
DEFC kY3 = kE2BT2+5 
DEFC kY4 = kE2BT2+6 
DEFC kY5 = kE2BT2+7 
DEFC kY6 = kE2BT2+8 
DEFC kY7 = kE2BT2+9 
DEFC kY8 = kE2BT2+10 
DEFC kY9 = kE2BT2+11 
DEFC kY0 = kE2BT2+12 
DEFC kX1T = kE2BT2+13 
DEFC kY1T = kE2BT2+14 
DEFC kX2T = kE2BT2+15 
DEFC kY2T = kE2BT2+16 
DEFC kX3T = kE2BT2+17 
DEFC kY3T = kE2BT2+18 
DEFC kX4T = kE2BT2+19 
DEFC kY4T = kE2BT2+20 
DEFC kX5T = kE2BT2+21 
DEFC kY5T = kE2BT2+22 
DEFC kX6T = kE2BT2+23 
DEFC kY6T = kE2BT2+24 
DEFC kR1 = kE2BT2+25 
DEFC kR2 = kE2BT2+26 
DEFC kR3 = kE2BT2+27 
DEFC kR4 = kE2BT2+28 
DEFC kR5 = kE2BT2+29 
DEFC kR6 = kE2BT2+30 
DEFC kGDB4 = kE2BT2+31 
DEFC kGDB5 = kE2BT2+32 
DEFC kGDB6 = kE2BT2+33 
DEFC kPic4 = kE2BT2+34 
DEFC kPic5 = kE2BT2+35 
DEFC kPic6 = kE2BT2+36 
DEFC kGDB7 = kE2BT2+37 
DEFC kGDB8 = kE2BT2+38 
DEFC kGDB9 = kE2BT2+39 
DEFC kGDB0 = kE2BT2+40 
DEFC kPic7 = kE2BT2+41 
DEFC kPic8 = kE2BT2+42 
DEFC kPic9 = kE2BT2+43 
DEFC kPic0 = kE2BT2+44 
DEFC kStatN = kE2BT2+45 
DEFC kXMean = kE2BT2+46 
DEFC kConj = kE2BT2+47 
DEFC kReal = kE2BT2+48 
DEFC kFAngle = kE2BT2+49 
DEFC kLCM = kE2BT2+50 
DEFC kGCD = kE2BT2+51 
DEFC kRandInt = kE2BT2+52 
DEFC kRandNorm = kE2BT2+53 
DEFC kToPolar = kE2BT2+54 
DEFC kToRect = kE2BT2+55 
DEFC kYMean = kE2BT2+56 
DEFC kStdX = kE2BT2+57 
DEFC kStdX1 = kE2BT2+58 
DEFC kw0 = kE2BT2+59 
DEFC kMatF = kE2BT2+60 
DEFC kMatG = kE2BT2+61 
DEFC kMatRH = kE2BT2+62 
DEFC kMatI = kE2BT2+63 
DEFC kMatJ = kE2BT2+64 
DEFC kYMean1 = kE2BT2+65 
DEFC kStdY = kE2BT2+66 
DEFC kStdY1 = kE2BT2+67 
DEFC kMatToLst = kE2BT2+68 
DEFC kLstToMat = kE2BT2+69 
DEFC kCumSum = kE2BT2+70 
DEFC kDeltaLst = kE2BT2+71 
DEFC kStdDev = kE2BT2+72 
DEFC kVariance = kE2BT2+73 
DEFC kLength = kE2BT2+74 
DEFC kEquToStrng = kE2BT2+75 
DEFC kStrngToEqu = kE2BT2+76 
DEFC kExpr = kE2BT2+77 
DEFC kSubStrng = kE2BT2+78 
DEFC kInStrng = kE2BT2+79 
DEFC kStr1 = kE2BT2+80 
DEFC kStr2 = kE2BT2+81 
DEFC kStr3 = kE2BT2+82 
DEFC kStr4 = kE2BT2+83 
DEFC kStr5 = kE2BT2+84 
DEFC kStr6 = kE2BT2+85 
DEFC kStr7 = kE2BT2+86 
DEFC kStr8 = kE2BT2+87 
DEFC kStr9 = kE2BT2+88 
DEFC kStr0 = kE2BT2+89 
DEFC kFinN = kE2BT2+90 
DEFC kFinI = kE2BT2+91 
DEFC kFinPV = kE2BT2+92 
DEFC kFinPMT = kE2BT2+93 
DEFC kFinFV = kE2BT2+94 
DEFC kFinPY = kE2BT2+95 
DEFC kFinCY = kE2BT2+96 
DEFC kFinFPMT = kE2BT2+97 
DEFC kFinFI = kE2BT2+98 
DEFC kFinFPV = kE2BT2+99 
DEFC kFinFN = kE2BT2+100 
DEFC kFinFFV = kE2BT2+101 
DEFC kFinNPV = kE2BT2+102 
DEFC kFinIRR = kE2BT2+103 
DEFC kFinBAL = kE2BT2+104 
DEFC kFinPRN = kE2BT2+105 
DEFC kFinINT = kE2BT2+106 
DEFC kSumX = kE2BT2+107 
DEFC kSumX2 = kE2BT2+108 
DEFC kFinToNom = kE2BT2+109 
DEFC kFinToEff = kE2BT2+110 
DEFC kFinDBD = kE2BT2+111 
DEFC kStatVP = kE2BT2+112 
DEFC kStatZ = kE2BT2+113 
DEFC kStatT = kE2BT2+114 
DEFC kStatChi = kE2BT2+115 
DEFC kStatF = kE2BT2+116 
DEFC kStatDF = kE2BT2+117 
DEFC kStatPhat = kE2BT2+118 
DEFC kStatPhat1 = kE2BT2+119 
DEFC kStatPhat2 = kE2BT2+120 
DEFC kStatMeanX1 = kE2BT2+121 
DEFC kStatMeanX2 = kE2BT2+122 
DEFC kStatStdX1 = kE2BT2+123 
DEFC kStatStdX2 = kE2BT2+124 
DEFC kStatStdXP = kE2BT2+125 
DEFC kStatN1 = kE2BT2+126 
DEFC kStatN2 = kE2BT2+127 
DEFC kStatLower = kE2BT2+128 
DEFC kStatUpper = kE2BT2+129 
DEFC kuw0 = kE2BT2+130 
DEFC kImag = kE2BT2+131 
DEFC kSumY = kE2BT2+132 
DEFC kXres = kE2BT2+133 
DEFC kStat_s = kE2BT2+134 
DEFC kSumY2 = kE2BT2+135 
DEFC kSumXY = kE2BT2+136 
DEFC kuXres = kE2BT2+137 
DEFC kModBox = kE2BT2+138 
DEFC kNormProb = kE2BT2+139 
DEFC kNormalPDF = kE2BT2+140 
DEFC kTPDF = kE2BT2+141 
DEFC kChiPDF = kE2BT2+142 
DEFC kFPDF = kE2BT2+143 
DEFC kMinY = kE2BT2+144 ; MinY

DEFC kRandBin = kE2BT2+145 
DEFC kRef = kE2BT2+146 
DEFC kRRef = kE2BT2+147 
DEFC kLRSqr = kE2BT2+148 
DEFC kBRSqr = kE2BT2+149 
DEFC kDiagOn = kE2BT2+150 
DEFC kDiagOff = kE2BT2+151 
DEFC kun1 = kE2BT2+152 ; FOR RCL USE WHEN GOTTEN FROM 82

DEFC kvn1 = kE2BT2+153 ; FOR RCL USE WHEN GOTTEN FROM 82

;
DEFC k83_00End = kvn1 ;end of original keys...

DEFC kArchive = k83_00End + 1 
DEFC kUnarchive = k83_00End + 2 
DEFC kAsm = k83_00End + 3 ; Asm(

DEFC kAsmPrgm = k83_00End + 4 ; AsmPrgm

DEFC kAsmComp = k83_00End + 5 ; AsmComp(

;
DEFC kcapAAcute = k83_00End + 6 
DEFC kcapAGrave = k83_00End + 7 
DEFC kcapACaret = k83_00End + 8 
DEFC kcapADier = k83_00End + 9 
DEFC kaAcute = k83_00End + 10 
DEFC kaGrave = k83_00End + 11 
DEFC kaCaret = k83_00End + 12 
DEFC kaDier = k83_00End + 13 
DEFC kcapEAcute = k83_00End + 14 
DEFC kcapEGrave = k83_00End + 15 
DEFC kcapECaret = k83_00End + 16 
DEFC kcapEDier = k83_00End + 17 
DEFC keAcute = k83_00End + 18 
DEFC keGrave = k83_00End + 19 
DEFC keCaret = k83_00End + 20 
DEFC keDier = k83_00End + 21 
DEFC kcapIAcute = k83_00End + 22 
DEFC kcapIGrave = k83_00End + 23 
DEFC kcapICaret = k83_00End + 24 
DEFC kcapIDier = k83_00End + 25 
DEFC kiAcute = k83_00End + 26 
DEFC kiGrave = k83_00End + 27 
DEFC kiCaret = k83_00End + 28 
DEFC kiDier = k83_00End + 29 
DEFC kcapOAcute = k83_00End + 30 
DEFC kcapOGrave = k83_00End + 31 
DEFC kcapOCaret = k83_00End + 32 
DEFC kcapODier = k83_00End + 33 
DEFC koAcute = k83_00End + 34 
DEFC koGrave = k83_00End + 35 
DEFC koCaret = k83_00End + 36 
DEFC koDier = k83_00End + 37 
DEFC kcapUAcute = k83_00End + 38 
DEFC kcapUGrave = k83_00End + 39 
DEFC kcapUCaret = k83_00End + 40 
DEFC kcapUDier = k83_00End + 41 
DEFC kuAcute = k83_00End + 42 
DEFC kuGrave = k83_00End + 43 
DEFC kuCaret = k83_00End + 44 
DEFC kuDier = k83_00End + 45 
DEFC kcapCCed = k83_00End + 46 
DEFC kcCed = k83_00End + 47 
DEFC kcapNTilde = k83_00End + 48 
DEFC knTilde = k83_00End + 49 
DEFC kaccent = k83_00End + 50 
DEFC kgrave = k83_00End + 51 
DEFC kdieresis = k83_00End + 52 
DEFC kquesDown = k83_00End + 53 
DEFC kexclamDown = k83_00End + 54 
DEFC kalpha = k83_00End + 55 
DEFC kbeta = k83_00End +  56 
DEFC kgamma = k83_00End +  57 
DEFC kcapDelta = k83_00End +  58 
DEFC kdelta = k83_00End +  59 
DEFC kepsilon = k83_00End +  60 
DEFC klambda = k83_00End +  61 
DEFC kmu = k83_00End +  62 
DEFC kpi2 = k83_00End +  63 
DEFC krho = k83_00End +  64 
DEFC kcapSigma = k83_00End +  65 
DEFC ksigma = k83_00End +  66 
DEFC ktau = k83_00End +  67 
DEFC kphi = k83_00End +  68 
DEFC kcapOmega = k83_00End +  69 
DEFC kphat = k83_00End +  70 
DEFC kchi2 = k83_00End +  71 
DEFC kstatF2 = k83_00End +  72 
DEFC kLa = k83_00End + 73 
DEFC kLb = k83_00End + 74 
DEFC kLc = k83_00End + 75 
DEFC kLd = k83_00End + 76 
DEFC kLe = k83_00End + 77 
DEFC kLf = k83_00End + 78 
DEFC kLg = k83_00End + 79 
DEFC kLh = k83_00End + 80 
DEFC kLi = k83_00End + 81 
DEFC kLj = k83_00End + 82 
DEFC kLk = k83_00End + 83 
DEFC kLl = k83_00End + 84 
DEFC kLm = k83_00End + 85 
DEFC kLsmalln = k83_00End +  86 
DEFC kLo = k83_00End +  87 
DEFC kLp = k83_00End +  88 
DEFC kLq = k83_00End +  89 
DEFC kLsmallr = k83_00End +  90 
DEFC kLs = k83_00End +  91 
DEFC kLt = k83_00End +  92 
DEFC kLu = k83_00End +  93 
DEFC kLv = k83_00End +  94 
DEFC kLw = k83_00End +  95 
DEFC kLx = k83_00End +  96 
DEFC kLy = k83_00End +  97 
DEFC kLz = k83_00End +  98 
DEFC kGarbageC = k83_00End +  99 ; GarbageCollect

;
DEFC kE2BT2_End = kGarbageC 
;
;======================================================================
;           TI-83 Plus Context Equates
;======================================================================
;
DEFC cxCmd = kQuit ;home screen

DEFC cxMatEdit = kMatrixEd ;matrix editor

DEFC cxPrgmEdit = kPrgmEd ;program editor

DEFC cxEquEdit = kYequ ;equation editor

DEFC cxGrRange = kWindow ;graph range editor

DEFC cxGrZfact = kZFactEd ;graph zoom factors editor

DEFC cxGraph = kGraph ;graph mode

DEFC cxStatEdit = kStatEd ;statistics list editor

DEFC cxPrgmInput = kPrgmInput ;programmed input

DEFC cxError = kError ;error handler

DEFC cxLinkIO = kLinkIO ;LINK I/O interface

DEFC cxMem = kResetMem ;reset memory

DEFC cxDefMem = kResetDef ;reset default

DEFC cxRAMApp = kChkRAM ;RAM usage screen

DEFC cxMode = kMode ;mode settings screen

DEFC cxErase = kDelMem ;memory erase

DEFC cxPrgmCreate = kPrgmCr ;PROGRAM CREATE

DEFC cxTableEditor = kTable ;TABLE EDITOR

DEFC cxTableSet = kTblSet ;TABLE SET UP

DEFC cxStatPlot = kStatP ;STAT PLOTS

DEFC cxInfStat = kInfStat ;Inferential Statistic

DEFC cxFormat = kFormat ;FORMAT CONTEXT

DEFC cxSolveTVM = kSolveTVM ;Solve TVM

DEFC cxSolveRoot = kSolveRoot ;Solve Root

DEFC lastOldApp = kExtApps ;external applications

DEFC cxextapps = kExtApps 
DEFC cxNewApps = kNewApps ;new cerberus applications

DEFC cxGroup = cxNewApps+0 ;1st new app.

DEFC cxUnGroup = cxNewApps+1 ;2nd new app.

DEFC lastNewApp = cxUnGroup ;last new app for this ver


;
;======================================================================
;           Scan Code Equates
;======================================================================;
DEFC skDown = 01h 
DEFC skLeft = 02h 
DEFC skRight = 03h 
DEFC skUp = 04h 
DEFC skEnter = 09h 
DEFC skAdd = 0Ah 
DEFC skSub = 0Bh 
DEFC skMul = 0Ch 
DEFC skDiv = 0Dh 
DEFC skPower = 0Eh 
DEFC skClear = 0Fh 
DEFC skChs = 11h 
DEFC sk3 = 12h 
DEFC sk6 = 13h 
DEFC sk9 = 14h 
DEFC skRParen = 15h 
DEFC skTan = 16h 
DEFC skVars = 17h 
DEFC skDecPnt = 19h 
DEFC sk2 = 1Ah 
DEFC sk5 = 1Bh 
DEFC sk8 = 1Ch 
DEFC skLParen = 1Dh 
DEFC skCos = 1Eh 
DEFC skPrgm = 1Fh 
DEFC skStat = 20h 
DEFC sk0 = 21h 
DEFC sk1 = 22h 
DEFC sk4 = 23h 
DEFC sk7 = 24h 
DEFC skComma = 25h 
DEFC skSin = 26h 
DEFC skMatrix = 27h 
DEFC skGraphvar = 28h 
DEFC skStore = 2Ah 
DEFC skLn = 2Bh 
DEFC skLog = 2Ch 
DEFC skSquare = 2Dh 
DEFC skRecip = 2Eh 
DEFC skMath = 2Fh 
DEFC skAlpha = 30h 
DEFC skGraph = 31h 
DEFC skTrace = 32h 
DEFC skZoom = 33h 
DEFC skWindow = 34h 
DEFC skYEqu = 35h 
DEFC sk2nd = 36h 
DEFC skMode = 37h 
DEFC skDel = 38h 
;
;======================================================================
;           Tokens
;======================================================================
;
DEFC EOSSTART = 0 
;
;
;   DISPLAY CONVERSIONS COME IMMEDIATELY BEFORE 'TSTORE'
;
DEFC DCONV = 01h 
;
DEFC tToDMS = DCONV ; 01h

DEFC tToDEC = DCONV+1 ; 02h

DEFC tToAbc = DCONV+2 ; 03h    > A b/c

;
DEFC tStore = DCONV+3 ; 04h Lstore                01

;
DEFC tBoxPlot = 05h 
;
DEFC BRACKS = 06h 
;
DEFC tLBrack = BRACKS ; 06h '['

DEFC tRBrack = BRACKS+1 ; 07h ']'

DEFC tLBrace = BRACKS+2 ; 08h '{'

DEFC tRBrace = BRACKS+3 ; 09h '}'

;
DEFC tPOST1 = BRACKS+4 
;
DEFC tFromRad = tPOST1 ; 0Ah Lradian

DEFC tFromDeg = tPOST1+1 ; 0Bh Ldegree

DEFC tRecip = tPOST1+2 ; 0Ch Linverse

DEFC tSqr = tPOST1+3 ; 0Dh Lsquare

DEFC tTrnspos = tPOST1+4 ; 0Eh Ltranspose

DEFC tCube = tPOST1+5 ; 0Fh '^3'

;
DEFC tLParen = 10h ; 10h '('

DEFC tRParen = 11h ; 11h ')'

;
;
DEFC IMUN = 12h 
;
DEFC tRound = IMUN ; 12h 'round'

DEFC tPxTst = IMUN+1 ; 13h 'PXL-TEST'

DEFC tAug = IMUN+2 ; 14h 'aug'

DEFC tRowSwap = IMUN+3 ; 15h 'rSwap'

DEFC tRowPlus = IMUN+4 ; 16h 'rAdd'

DEFC tmRow = IMUN+5 ; 17h 'multR'

DEFC tmRowPlus = IMUN+6 ; 18h 'mRAdd'

DEFC tMax = IMUN+7 ; 19h 'max'

DEFC tMin = IMUN+8 ; 1Ah 'min'

DEFC tRToPr = IMUN+9 ; 1Bh 'R>Pr

DEFC tRToPo = IMUN+10 ; 1Ch 'R>Po

DEFC tPToRx = IMUN+11 ; 1Dh 'P>Rx

DEFC tPToRy = IMUN+12 ; 1Eh 'P>Ry

DEFC tMedian = IMUN+13 ; 1Fh 'MEDIAN

DEFC tRandM = IMUN+14 ; 20h 'randM'

DEFC tMean = IMUN+15 ; 21h

DEFC tRoot = IMUN+16 ; 22h 'ROOT'

DEFC tSeries = IMUN+17 ; 23h 'seq'

DEFC tFnInt = IMUN+18 ; 24h 'fnInt'

DEFC tNDeriv = IMUN+19 ; 25h 'fnIr'

DEFC tEvalF = IMUN+20 ; 26h

DEFC tFmin = IMUN+21 ; 27h

DEFC tFmax = IMUN+22 ; 28h

;
DEFC tEOSEL = IMUN+23 
;
DEFC tSpace = tEOSEL ; 29h   ' '

DEFC tString = tEOSEL+1 ; 2Ah  '"'

DEFC tComma = tEOSEL+2 ; 2Bh  ','

;
;
DEFC tii = 2Ch ; i

;
;======================================================================
;           Postfix Functions
;======================================================================
;
DEFC tPost = 2Dh 
;
DEFC tFact = tPost ; 2Dh '!'

;
DEFC tCubicR = 2Eh 
DEFC tQuartR = 2Fh 

;======================================================================
;           Number Tokens 
;======================================================================
;
DEFC NUMS = 30h 
;
DEFC t0 = NUMS ; 30h

DEFC t1 = NUMS+1 ; 31h

DEFC t2 = NUMS+2 ; 32h

DEFC t3 = NUMS+3 ; 33h

DEFC t4 = NUMS+4 ; 34h

DEFC t5 = NUMS+5 ; 35h

DEFC t6 = NUMS+6 ; 36h

DEFC t7 = NUMS+7 ; 37h

DEFC t8 = NUMS+8 ; 38h

DEFC t9 = NUMS+9 ; 39h

DEFC tDecPt = NUMS+10 ; 3Ah

DEFC tee = NUMS+11 ; 3Bh

;
;======================================================================
;            BINARY OP
;======================================================================
;
DEFC tOr = 3Ch ; 3Ch  '_or_'

DEFC tXor = 3Dh ; 3Dh

;
DEFC tColon = 3Eh ; 3Eh ':'

DEFC tEnter = 3Fh ; 3Fh  Lenter

;
DEFC tAnd = 40h ; 40h  '_and_'       

;
;======================================================================
;            LETTER TOKENS   
;======================================================================

;
DEFC LET = 41h 
;
DEFC tA = LET ; 41h

DEFC tB = LET+1 ; 42h

DEFC tC = LET+2 ; 43h

DEFC tD = LET+3 ; 44h

DEFC tE = LET+4 ; 45h

DEFC tF = LET+5 ; 46h

DEFC tG = LET+6 ; 47h

DEFC tH = LET+7 ; 48h

DEFC tI = LET+8 ; 49h

DEFC tJ = LET+9 ; 4Ah

DEFC tK = LET+10 ; 4Bh

DEFC tL = LET+11 ; 4Ch

DEFC tM = LET+12 ; 4Dh

DEFC tN = LET+13 ; 4Eh

DEFC tO = LET+14 ; 4Fh

DEFC tP = LET+15 ; 50h

DEFC tQ = LET+16 ; 51h

DEFC tR = LET+17 ; 52h

DEFC tS = LET+18 ; 53h

DEFC tT = LET+19 ; 54h

DEFC tU = LET+20 ; 55h

DEFC tV = LET+21 ; 56h

DEFC tW = LET+22 ; 57h

DEFC tX = LET+23 ; 58h

DEFC tY = LET+24 ; 59h

DEFC tZ = LET+25 ; 5Ah

DEFC tTheta = LET+26 ; 5Bh

;
;======================================================================
;   THESE VAR TOKENS ARE 1ST OF A DOUBLE TOKEN 
;======================================================================

;
DEFC vToks = LET+27 ;

;
;       USER MATRIX TOKEN, 2ND TOKEN NEEDED FOR NAME
;
DEFC tVarMat = vToks ; 5Ch

;
;       USER LIST TOKEN, 2ND TOKEN NEEDED FOR NAME
;
DEFC tVarLst = vToks+1 ; 5Dh

;
;       USER EQUATION TOKEN, 2ND TOKEN NEEDED FOR NAME
;
DEFC tVarEqu = vToks+2 ; 5Eh

DEFC tProg = vToks+3 ; 5Fh

;
;       USER PICT TOKEN, 2ND TOKEN NEEDED FOR NAME
;
DEFC tVarPict = vToks+4 ; 60h

;
;       USER GDB TOKEN, 2ND TOKEN NEEDED FOR NAME
;
DEFC tVarGDB = vToks+5 ; 61h

DEFC tVarOut = vToks+6 ; 62h

DEFC tVarSys = vToks+7 ; 63h

;
;
;======================================================================
;            Mode Setting Commands
;======================================================================

;
DEFC MODESA = vToks+8 ; 64h

;
DEFC tRad = MODESA ; 64h 'Radian'

DEFC tDeg = MODESA+1 ; 65h 'Degree'

DEFC tNormF = MODESA+2 ; 66h 'Normal'

DEFC tSci = MODESA+3 ; 67h 'Sci'

DEFC tEng = MODESA+4 ; 68h 'Eng'

DEFC tFloat = MODESA+5 ; 69h 'Float'

;
DEFC CMPS = 6Ah 
;
DEFC tEQ = CMPS ; 6Ah '=='

DEFC tLT = CMPS+1 ; 6Bh '<'

DEFC tGT = CMPS+2 ; 6Ch '>'

DEFC tLE = CMPS+3 ; 6Dh LLE

DEFC tGE = CMPS+4 ; 6Eh LGE

DEFC tNE = CMPS+5 ; 6Fh LNE

;
;======================================================================
;            BINARY OP
;======================================================================
;
DEFC tAdd = 70h ; 70h '+'

DEFC tSub = 71h ; 71h '-'

DEFC tAns = 72h ; 72h

;
;======================================================================
;            Mode Setting Commands
;======================================================================
;
DEFC MODES = 73h 
;
DEFC tFix = MODES ; 73h 'Fix_'

DEFC tSplitOn = MODES+1 ; 74h

DEFC tFullScreen = MODES+2 ; 75h

DEFC tStndrd = MODES+3 ; 76h 'Func'

DEFC tParam = MODES+4 ; 77h 'Param'

DEFC tPolar = MODES+5 ; 78h 'Pol'

DEFC tSeqG = MODES+6 ; 79h

DEFC tAFillOn = MODES+7 ; 7Ah 'AUTO FILL ON

DEFC tAFillOff = MODES+8 ; 7Bh

DEFC tACalcOn = MODES+9 ; 7Ch

DEFC tACalcOff = MODES+10 ; 7Dh 'AutoFill OFF

;
;       GRAPH FORMAT TOKENS ARE 2 BYTE TOKENS
;
DEFC tGFormat = MODES+11 ; 7Eh

;
DEFC tBoxIcon = 7Fh 
DEFC tCrossIcon = 80h 
DEFC tDotIcon = 81h 
;
;======================================================================
;            (More) BINARY OP
;======================================================================
;
DEFC tMul = 82h ; 82h  '*'

DEFC tDiv = 83h ; 83h  '/'

;
;======================================================================
;            SOME GRAPH COMMANDS
;======================================================================
;
DEFC GRCMDS = 84h 
;
DEFC tTrace = GRCMDS ; 84h 'Trace'

DEFC tClDrw = GRCMDS+1 ; 85h 'ClDrw'

DEFC tZoomStd = GRCMDS+2 ; 86h 'ZStd'

DEFC tZoomtrg = GRCMDS+3 ; 87h 'Ztrg'

DEFC tZoomBox = GRCMDS+4 ; 88h 'ZBOX'

DEFC tZoomIn = GRCMDS+5 ; 89h 'ZIn'

DEFC tZoomOut = GRCMDS+6 ; 8Ah 'ZOut'

DEFC tZoomSqr = GRCMDS+7 ; 8Bh 'ZSqr'

DEFC tZoomInt = GRCMDS+8 ; 8Ch 'ZInt'

DEFC tZoomPrev = GRCMDS+9 ; 8Dh 'ZPrev'

DEFC tZoomDec = GRCMDS+10 ; 8Eh 'ZDecm'

DEFC tZoomStat = GRCMDS+11 ; 8Fh 'ZStat

DEFC tUsrZm = GRCMDS+12 ; 90h 'ZRcl'

DEFC tPrtScrn = GRCMDS+13 ; 91h 'PrtScrn'

DEFC tZoomSto = GRCMDS+14 ; 92h  ZOOM STORE

DEFC tText = GRCMDS+15 ; 93h

;
;======================================================================
;           BINARY OP  (Combination & Permutation)
;======================================================================
;
DEFC tnPr = GRCMDS+16 ; 94h '_nPr_'

DEFC tnCr = GRCMDS+17 ; 95h '_nCr_'

;
;======================================================================
;           MORE GRAPH COMMANDS
;======================================================================
;
DEFC tYOn = GRCMDS+18 ; 96h 'FnOn_'

DEFC tYOff = GRCMDS+19 ; 97h 'FnOff_'

DEFC tStPic = GRCMDS+20 ; 98h 'StPic_'

DEFC tRcPic = GRCMDS+21 ; 99h 'RcPic_'

DEFC tStoDB = GRCMDS+22 ; 9Ah 'StGDB_'

DEFC tRclDB = GRCMDS+23 ; 9Bh 'RcGDB_'

DEFC tLine = GRCMDS+24 ; 9Ch 'Line'

DEFC tVert = GRCMDS+25 ; 9Dh 'Vert_'

DEFC tPtOn = GRCMDS+26 ; 9Eh 'PtOn'

DEFC tPtOff = GRCMDS+27 ; 9Fh 'PtOff'

;
;======================================================================
;           TOKEN A0 CANNOT BE AN EOS FUNCTION
;           SINCE LOW MULT=A0 ALREADY
;======================================================================
;
DEFC tPtChg = GRCMDS+28 ; A0h 'PtChg'

DEFC tPXOn = GRCMDS+29 ; A1h

DEFC tPXOff = GRCMDS+30 ; A2h

DEFC tPXChg = GRCMDS+31 ; A3h

DEFC tShade = GRCMDS+32 ; A4h 'Shade'

DEFC tCircl = GRCMDS+33 ; A5h 'Circl'

DEFC tHorz = GRCMDS+34 ; A6h 'HORIZONTAL'

DEFC tTanLn = GRCMDS+35 ; A7h 'TanLn'

DEFC tDrInv = GRCMDS+36 ; A8h 'DrInv_'

DEFC tDrawF = GRCMDS+37 ; A9h 'DrawF_'

;
DEFC tVarStrng = 0AAh 
;
;======================================================================
;           Functions with No Arguments                                    
;======================================================================
;
DEFC NOARG = 0ABh 
;
DEFC tRand = NOARG ; ABh 'rand'

DEFC tPi = NOARG+1 ; ACh  Lpi

DEFC tGetKey = NOARG+2 ; ADh 'getKy'

;
;
DEFC tAPost = tGetKey+1 ; APOSTROPHY

DEFC tQuest = tAPost+1 ; QUESTION MARK

;
;
DEFC UNARY = tQuest+1 ; B0h

;
DEFC tChs = UNARY ; B0h

DEFC tInt = UNARY+1 ; B1h

DEFC tAbs = UNARY+2 ; B2h

DEFC tDet = UNARY+3 ; B3h

DEFC tIdent = UNARY+4 ; B4h

DEFC tDim = UNARY+5 ; B5h

DEFC tSum = UNARY+6 ; B6h

DEFC tProd = UNARY+7 ; B7h

DEFC tNot = UNARY+8 ; B8h

DEFC tIPart = UNARY+9 ; B9h

DEFC tFPart = UNARY+10 ; BAh

;
;
;======================================================================
;           NEW 2 BYTE TOKENS
;======================================================================
;
DEFC t2ByteTok = 0BBh ;

;
;
DEFC UNARYLR = UNARY+12 
;
DEFC tSqrt = UNARYLR ; BCh

DEFC tCubRt = UNARYLR+1 ; BDh

DEFC tLn = UNARYLR+2 ; BEh

DEFC tExp = UNARYLR+3 ; BFh

DEFC tLog = UNARYLR+4 ; C0h

DEFC tALog = UNARYLR+5 ; C1h

DEFC tSin = UNARYLR+6 ; C2h

DEFC tASin = UNARYLR+7 ; C3h

DEFC tCos = UNARYLR+8 ; C4h

DEFC tACos = UNARYLR+9 ; C5h

DEFC tTan = UNARYLR+10 ; C6h

DEFC tATan = UNARYLR+11 ; C7h

DEFC tSinH = UNARYLR+12 ; C8h

DEFC tASinH = UNARYLR+13 ; C9h

DEFC tCoshH = UNARYLR+14 ; CAh

DEFC tACosH = UNARYLR+15 ; CBh

DEFC tTanH = UNARYLR+16 ; CCh

DEFC tATanH = UNARYLR+17 ; CDh

; 
;======================================================================
;           SOME PROGRAMMING COMMANDS                                      
;======================================================================
;
DEFC PROGTOK = UNARYLR+18 
;
DEFC tIf = PROGTOK ; CEh

DEFC tThen = PROGTOK+1 ; CFh

DEFC tElse = PROGTOK+2 ; D0h

DEFC tWhile = PROGTOK+3 ; D1h

DEFC tRepeat = PROGTOK+4 ; D2h

DEFC tFor = PROGTOK+5 ; D3h

DEFC tEnd = PROGTOK+6 ; D4h

DEFC tReturn = PROGTOK+7 ; D5h

DEFC tLbl = PROGTOK+8 ; D6h   'Lbl_'

DEFC tGoto = PROGTOK+9 ; D7h   'Goto_'

DEFC tPause = PROGTOK+10 ; D8h   'Pause_'

DEFC tStop = PROGTOK+11 ; D9h   'Stop'

DEFC tISG = PROGTOK+12 ; DAh   'IS>'

DEFC tDSL = PROGTOK+13 ; DBh   'DS<'

DEFC tInput = PROGTOK+14 ; DCh   'Input_'

DEFC tPrompt = PROGTOK+15 ; DDh   'Prompt_'

DEFC tDisp = PROGTOK+16 ; DEh   'Disp_'

DEFC tDispG = PROGTOK+17 ; DFh   'DispG'

;
DEFC tOutput = PROGTOK+18 ; E0h    'Outpt'

DEFC tClLCD = PROGTOK+19 ; E1h    'ClLCD'

DEFC tConst = PROGTOK+20 ; E2h    'Fill'

DEFC tSortA = PROGTOK+21 ; E3h    'sortA_'

DEFC tSortD = PROGTOK+22 ; E4h    'sortD_'

DEFC tDispTab = PROGTOK+23 ; E5h    'Disp Table

DEFC tMenu = PROGTOK+24 ; E6h    'Menu'

DEFC tSendMBL = PROGTOK+25 ; E7h    'SEND'

DEFC tGetMBL = PROGTOK+26 ; E8h    'GET'

;
;======================================================================
;           STAT PLOT COMMANDS                                             
;======================================================================
;
DEFC statPCmd = PROGTOK+27 
;
DEFC tPlotOn = statPCmd ; E9h     ' PLOTSON'

DEFC tPlotOff = statPCmd+1 ; EAh     ' PLOTSOFF

;
DEFC tListName = 0EBh ; LIST DESIGNATOR

;
DEFC tPlot1 = 0ECh 
DEFC tPlot2 = 0EDh 
DEFC tPlot3 = 0EEh 
;
DEFC tUnused01 = 0EFh ;        available?

;
DEFC tPower = 0F0h ;        '^'

DEFC tXRoot = 0F1h ;        LsupX,Lroot


DEFC STATCMD = 0F2h 
;
DEFC tOneVar = STATCMD ; F2h    'OneVar_'

DEFC tTwoVar = STATCMD+1 ; F3h

DEFC tLR = STATCMD+2 ; F4h    'LinR(A+BX

DEFC tLRExp = STATCMD+3 ; F5h    'ExpR_'

DEFC tLRLn = STATCMD+4 ; F6h    'LnR_'

DEFC tLRPwr = STATCMD+5 ; F7h    'PwrR_'

DEFC tMedMed = STATCMD+6 ; F8h

DEFC tQuad = STATCMD+7 ; F9h

DEFC tClrLst = STATCMD+8 ; FAh    'CLEAR LIST

DEFC tClrTbl = STATCMD+9 ; FBh    CLEAR TABLE

DEFC tHist = STATCMD+10 ; FCh    'Hist_'

DEFC txyLine = STATCMD+11 ; FDh    'xyline_'

DEFC tScatter = STATCMD+12 ; FEh    'Scatter_'

DEFC tLR1 = STATCMD+13 ; FFh    'LINR(AX+B


;       
;======================================================================
;           2ND HALF OF GRAPH FORMAT TOKENS
;======================================================================
;           Format settings commands
;
DEFC GFMT = 0 
;
DEFC tSeq = GFMT ; 'SeqG'

DEFC tSimulG = GFMT+1 ; 'SimulG'

DEFC tPolarG = GFMT+2 ; 'PolarGC'

DEFC tRectG = GFMT+3 ; 'RectGC'

DEFC tCoordOn = GFMT+4 ; 'CoordOn'

DEFC tCoordOff = GFMT+5 ; 'CoordOff'

DEFC tDrawLine = GFMT+6 ; 'DrawLine'

DEFC tDrawDot = GFMT+7 ; 'DrawDot'

DEFC tAxisOn = GFMT+8 ; 'AxesOn'

DEFC tAxisOff = GFMT+9 ; 'AxesOff'

DEFC tGridOn = GFMT+10 ; 'GridOn'

DEFC tGridOff = GFMT+11 ; 'GridOff'

DEFC tLblOn = GFMT+12 ; 'LabelOn'

DEFC tLblOff = GFMT+13 ; 'LabelOff'

DEFC tWebOn = GFMT+14 ; 'WebOn'

DEFC tWebOff = GFMT+15 ; 'WebOFF'

DEFC tuv = GFMT+16 ; U vs V

DEFC tvw = GFMT+17 ; V vs W

DEFC tuw = GFMT+18 ; U vs W

;
;======================================================================
;           2ND HALF OF USER MATRIX TOKENS                                 
;======================================================================
;
DEFC tMatA = 00h ; MAT A

DEFC tMatB = 01h ; MAT B

DEFC tMatC = 02h ; MAT C

DEFC tMatD = 03h ; MAT D

DEFC tMatE = 04h ; MAT E

DEFC tMatF = 05h ; MAT F

DEFC tMatG = 06h ; MAT G

DEFC tMatH = 07h ; MAT H

DEFC tMatI = 08h ; MAT I

DEFC tMatJ = 09h ; MAT J

;      
;======================================================================
;           2ND HALF OF USER LIST TOKENS
;======================================================================
;
DEFC tL1 = 00h ; LIST 1

DEFC tL2 = 01h ; LIST 2

DEFC tL3 = 02h ; LIST 3

DEFC tL4 = 03h ; LIST 4

DEFC tL5 = 04h ; LIST 5

DEFC tL6 = 05h ; LIST 6


;
;======================================================================
;           2ND HALF OF USER EQUATION TOKENS
;======================================================================
;
;       "Y" EQUATIONS HAVE BIT 4 SET
;
DEFC tY1 = 10h ; Y1

DEFC tY2 = 11h ; Y2

DEFC tY3 = 12h ; Y3

DEFC tY4 = 13h ; Y4

DEFC tY5 = 14h ; Y5

DEFC tY6 = 15h ; Y6

DEFC tY7 = 16h ; Y7

DEFC tY8 = 17h ; Y8

DEFC tY9 = 18h ; Y9

DEFC tY0 = 19h ; Y0

;
;       PARAM EQUATIONS HAVE BIT 5 SET
;
DEFC tX1T = 20h ; X1t

DEFC tY1T = 21h ; Y1t

DEFC tX2T = 22h ; X2t

DEFC tY2T = 23h ; Y2t

DEFC tX3T = 24h ; X3t

DEFC tY3T = 25h ; Y3t

DEFC tX4T = 26h ; X4t

DEFC tY4T = 27h ; Y4t

DEFC tX5T = 28h ; X5t

DEFC tY5T = 29h ; Y5t

DEFC tX6T = 2Ah ; X6t

DEFC tY6T = 2Bh ; Y6t

;
;       POLAR EQUATIONS HAVE BIT 6 SET
;
DEFC tR1 = 40h ; R1

DEFC tR2 = 41h ; R2

DEFC tR3 = 42h ; R3

DEFC tR4 = 43h ; R4

DEFC tR5 = 44h ; R5

DEFC tR6 = 45h ; R6

;
;       RECURSION EQUATIONS HAVE BIT 7 SET
;
DEFC tun = 80h ; Un

DEFC tvn = 81h ; Vn

DEFC twn = 82h ; Wn

;
;======================================================================
;           2ND HALF OF USER PICTURE TOKENS                                
;======================================================================
;
DEFC tPic1 = 00h ; PIC1

DEFC tPic2 = 01h ; PIC2

DEFC tPic3 = 02h ; PIC3

DEFC tPic4 = 03h ; PIC4

DEFC tPic5 = 04h ; PIC5

DEFC tPic6 = 05h ; PIC6

DEFC tPic7 = 06h ; PIC7

DEFC tPic8 = 07h ; PIC8

DEFC tPic9 = 08h ; PIC9

DEFC tPic0 = 09h ; PIC0

; 
;======================================================================
;           2ND HALF OF USER GRAPH DATABASE TOKENS                         
;======================================================================
;
DEFC tGDB1 = 00h ; GDB1

DEFC tGDB2 = 01h ; GDB2

DEFC tGDB3 = 02h ; GDB3

DEFC tGDB4 = 03h ; GDB4

DEFC tGDB5 = 04h ; GDB5

DEFC tGDB6 = 05h ; GDB6

DEFC tGDB7 = 06h ; GDB7

DEFC tGDB8 = 07h ; GDB8

DEFC tGDB9 = 08h ; GDB9

DEFC tGDB0 = 09h ; GDB0

;  
;======================================================================
;           2ND HALF OF STRING VARS                                        
;======================================================================
;
DEFC tStr1 = 00h 
DEFC tStr2 = 01h 
DEFC tStr3 = 02h 
DEFC tStr4 = 03h 
DEFC tStr5 = 04h 
DEFC tStr6 = 05h 
DEFC tStr7 = 06h 
DEFC tStr8 = 07h 
DEFC tStr9 = 08h 
DEFC tStr0 = 09h 

; 
;======================================================================
;           2ND HALF OF SYSTEM OUTPUT ONLY VARIABLES                       
;======================================================================
;
;
;   OPEN        EQU       00h
;
DEFC tRegEq = 01h ; REGRESSION EQUATION

;
DEFC tStatN = 02h ; STATISTICS N

;
DEFC tXMean = 03h ; X MEAN

DEFC tSumX = 04h ; SUM(X)

DEFC tSumXSqr = 05h ; SUM(X^2)

DEFC tStdX = 06h ; STANDARD DEV X

DEFC tStdPX = 07h ; STANDARD DEV POP X

DEFC tMinX = 08h ; Min X VALUE

DEFC tMaxX = 09h ; Max X VALUE

;
DEFC tMinY = 0Ah ; Min Y VALUE

DEFC tMaxY = 0Bh ; Max Y VALUE

DEFC tYmean = 0Ch ; Y MEAN

DEFC tSumY = 0Dh ; SUM(Y)

DEFC tSumYSqr = 0Eh ; SUM(Y^2)

DEFC tStdY = 0Fh ; STANDARD DEV Y

DEFC tStdPY = 10h ; STANDARD DEV POP Y

;
DEFC tSumXY = 11h ; SUM(XY)

DEFC tCorr = 12h ; CORRELATION

DEFC tMedX = 13h ; MED(X)

DEFC tQ1 = 14h ; 1ST QUADRANT OF X

DEFC tQ3 = 15h ; 3RD QUADRANT OF X

DEFC tQuadA = 16h ; 1ST TERM OF QUAD POLY REG/ Y-INT

DEFC tQuadB = 17h ; 2ND TERM OF QUAD POLY REG/ SLOPE

DEFC tQuadC = 18h ; 3RD TERM OF QUAD POLY REG

DEFC tCubeD = 19h ; 4TH TERM OF CUBIC POLY REG

DEFC tQuartE = 1Ah ; 5TH TERM OF QUART POLY REG

DEFC tMedX1 = 1Bh ; x1 FOR MED-MED

DEFC tMedX2 = 1Ch ; x2 FOR MED-MED

DEFC tMedX3 = 1Dh ; x3 FOR MED-MED

DEFC tMedY1 = 1Eh ; y1 FOR MED-MED

DEFC tMedY2 = 1Fh ; y2 FOR MED-MED

DEFC tMedY3 = 20h ; y3 FOR MED-MED

;
DEFC tRecurn = 21h ; RECURSION N

DEFC tStatP = 22h 
DEFC tStatZ = 23h 
DEFC tStatT = 24h 
DEFC tStatChi = 25h 
DEFC tStatF = 26h 
DEFC tStatDF = 27h 
DEFC tStatPhat = 28h 
DEFC tStatPhat1 = 29h 
DEFC tStatPhat2 = 2Ah 
DEFC tStatMeanX1 = 2Bh 
DEFC tStatStdX1 = 2Ch 
DEFC tStatN1 = 2Dh 
DEFC tStatMeanX2 = 2Eh 
DEFC tStatStdX2 = 2Fh 
DEFC tStatN2 = 30h 
DEFC tStatStdXP = 31h 
DEFC tStatLower = 32h 
DEFC tStatUpper = 33h 
DEFC tStat_s = 34h 
DEFC tLRSqr = 35h ; r^2

DEFC tBRSqr = 36h ; R^2

;
;======================================================================
;       These next tokens are only used to access the data
;       they are display only and the user cannot access them at all
;======================================================================
;
DEFC tF_DF = 37h ; ANOFAV FACTOR DF

DEFC tF_SS = 38h ; ANOFAV FACTOR SS

DEFC tF_MS = 39h ; ANOFAV FACTOR MS

DEFC tE_DF = 3Ah ; ANOFAV ERROR DF

DEFC tE_SS = 3Bh ; ANOFAV ERROR SS

DEFC tE_MS = 3Ch ; ANOFAV ERROR MS

;
;
;======================================================================
;           2ND HALF OF SYSTEM INPUT/OUTPUT VARIABLES
;======================================================================
;      SYSTEM VARIABLE EQUATES
;
DEFC tuXscl = 0 
DEFC tuYscl = 1 
DEFC tXscl = 2 
DEFC tYscl = 3 
DEFC tRecuru0 = 4 ; U 1ST INITIAL COND

DEFC tRecurv0 = 5 ; V 1ST INITIAL COND

DEFC tun1 = 6 ; U(N-1)    ; NOT USED

DEFC tvn1 = 7 ; V(N-1)    ; NOT USED

DEFC tuRecuru0 = 8 ;

DEFC tuRecurv0 = 9 ;

;
DEFC tXmin = 0Ah 
DEFC tXmax = 0Bh 
DEFC tYmin = 0Ch 
DEFC tYmax = 0Dh 
DEFC tTmin = 0Eh 
DEFC tTmax = 0Fh 
DEFC tThetaMin = 10h 
DEFC tThetaMax = 11h 
DEFC tuXmin = 12h 
DEFC tuXmax = 13h 
DEFC tuYmin = 14h 
DEFC tuYmax = 15h 
DEFC tuThetMin = 16h 
DEFC tuThetMax = 17h 
DEFC tuTmin = 18h 
DEFC tuTmax = 19h 
DEFC tTblMin = 1Ah 
DEFC tPlotStart = 1Bh 
DEFC tuPlotStart = 1Ch 
DEFC tnMax = 1Dh 
DEFC tunMax = 1Eh 
DEFC tnMin = 1Fh 
DEFC tunMin = 20h 
;
DEFC tTblStep = 21h 
DEFC tTStep = 22h 
DEFC tThetaStep = 23h 
DEFC tuTStep = 24h 
DEFC tuThetStep = 25h 
;
DEFC tDeltaX = 26h 
DEFC tDeltaY = 27h 
;
DEFC tXFact = 28h 
DEFC tYFact = 29h 
;
DEFC tTblInput = 2Ah 
;
DEFC tFinN = 2Bh 
DEFC tFinI = 2Ch 
DEFC tFinPV = 2Dh 
DEFC tFinPMT = 2Eh 
DEFC tFinFV = 2Fh 
DEFC tFinPY = 30h 
DEFC tFinCY = 31h 
;
DEFC tRecurw0 = 32h ; w0(1)

DEFC tuRecurw0 = 33h 
;
DEFC tPlotStep = 34h 
DEFC tuPlotStep = 35h 
;
DEFC tXres = 36h 
DEFC tuXres = 37h 
;
DEFC tRecuru02 = 38h ; u0(2)

DEFC tuRecuru02 = 39h 
DEFC tRecurv02 = 3Ch ; v0(2)

DEFC tuRecurv02 = 3Dh 
DEFC tRecurw02 = 3Eh ; w0(2)

DEFC tuRecurw02 = 3Fh 
;
;======================================================================
;           2nd byte of t2ByteTok tokens
;======================================================================
;
DEFC tFinNPV = 00h ;

DEFC tFinIRR = 01h ;

DEFC tFinBAL = 02h ;

DEFC tFinPRN = 03h ;

DEFC tFinINT = 04h ;

DEFC tFinToNom = 05h ;

DEFC tFinToEff = 06h ;

DEFC tFinDBD = 07h ;

DEFC tLCM = 08h ;

DEFC tGCD = 09h ;

DEFC tRandInt = 0Ah ;

DEFC tRandBin = 0Bh ;

DEFC tSubStrng = 0Ch ;

DEFC tStdDev = 0Dh ;

DEFC tVariance = 0Eh ;

DEFC tInStrng = 0Fh ;

DEFC tDNormal = 10h ;

DEFC tInvNorm = 11h ;

DEFC tDT = 12h ;

DEFC tChI = 13h ;

DEFC tDF = 14h ;

DEFC tBINPDF = 15h ;

DEFC tBINCDF = 16h ;

DEFC tPOIPDF = 17h ;

DEFC tPOICDF = 18h ;

DEFC tGEOPDF = 19h ;

DEFC tGEOCDF = 1Ah ;

DEFC tNormalPDF = 1Bh ;

DEFC tTPDF = 1Ch ;

DEFC tChiPDF = 1Dh ;

DEFC tFPDF = 1Eh ;

DEFC tRandNorm = 1Fh ;

DEFC tFinFPMT = 20h ;

DEFC tFinFI = 21h ;

DEFC tFinFPV = 22h ;

DEFC tFinFN = 23h ;

DEFC tFinFFV = 24h ;

DEFC tConj = 25h ;

DEFC tReal = 26h ;

DEFC tImag = 27h ;

DEFC tAngle = 28h ;

DEFC tCumSum = 29h ;

DEFC tExpr = 2Ah ;

DEFC tLength = 2Bh ;

DEFC tDeltaLst = 2Ch ;

DEFC tRef = 2Dh ;

DEFC tRRef = 2Eh ;

DEFC tToRect = 2Fh ;

DEFC tToPolar = 30h ;

DEFC tConste = 31h ;

DEFC tSinReg = 32h ;

DEFC tLogistic = 33h ;

DEFC tLinRegTTest = 34h ;

DEFC tShadeNorm = 35h ;

DEFC tShadeT = 36h ;

DEFC tShadeChi = 37h ;

DEFC tShadeF = 38h ;

DEFC tMatToLst = 39h ;

DEFC tLstToMat = 3Ah ;

DEFC tZTest = 3Bh ;

DEFC tTTest = 3Ch ;

DEFC t2SampZTest = 3Dh ;

DEFC t1PropZTest = 3Eh ;

DEFC t2PropZTest = 3Fh ;

DEFC tChiTest = 40h ;

DEFC tZIntVal = 41h ;

DEFC t2SampZInt = 42h ;

DEFC t1PropZInt = 43h ;

DEFC t2PropZInt = 44h ;

DEFC tGraphStyle = 45h ;

DEFC t2SampTTest = 46h ;

DEFC t2SampFTest = 47h ;

DEFC tTIntVal = 48h ;

DEFC t2SampTInt = 49h ;

DEFC tSetupLst = 4Ah ;

DEFC tFinPMTend = 4Bh ;

DEFC tFinPMTbeg = 4Ch ;

DEFC tRealM = 4Dh ;

DEFC tPolarM = 4Eh ;

DEFC tRectM = 4Fh ;

DEFC tExprOn = 50h ;

DEFC tExprOff = 51h ;

DEFC tClrAllLst = 52h ;

DEFC tGetCalc = 53h ;

DEFC tDelVar = 54h ;

DEFC tEquToStrng = 55h ;

DEFC tStrngToEqu = 56h ;

DEFC tDelLast = 57h ;

DEFC tSelect = 58h ;

DEFC tANOVA = 59h ;

DEFC tModBox = 5Ah ;

DEFC tNormProb = 5Bh ;

;
;
DEFC tMGT = 64h ; VERTICAL SPLIT

DEFC tZFit = 65h ; ZOOM FIT

DEFC tDiag_on = 66h ; DIANOSTIC DISPLAY ON

DEFC tDiag_off = 67h ; DIANOSTIC DISPLAY OFF

DEFC tOkEnd2v0 = 67h ;end of 2byte tokens for version 0.

DEFC tArchive = 68h ;archive

DEFC tUnarchive = 69h ;unarchive

DEFC tasm = 6Ah 
DEFC tasmComp = 6Bh ; asm compile

DEFC tasmPrgm = 6Ch ; signifies a program is asm

DEFC tasmCmp = 6Dh ; asm program is compiled

;
DEFC tLcapAAcute = 6Eh 
DEFC tLcapAGrave = 6Fh 
DEFC tLcapACaret = 70h 
DEFC tLcapADier = 71h 
DEFC tLaAcute = 72h 
DEFC tLaGrave = 73h 
DEFC tLaCaret = 74h 
DEFC tLaDier = 75h 
DEFC tLcapEAcute = 76h 
DEFC tLcapEGrave = 77h 
DEFC tLcapECaret = 78h 
DEFC tLcapEDier = 79h 
DEFC tLeAcute = 7Ah 
DEFC tLeGrave = 7Bh 
DEFC tLeCaret = 7Ch 
DEFC tLeDier = 7Dh 
;
DEFC tLcapIGrave = 7Fh 
DEFC tLcapICaret = 80h 
DEFC tLcapIDier = 81h 
DEFC tLiAcute = 82h 
DEFC tLiGrave = 83h 
DEFC tLiCaret = 84h 
DEFC tLiDier = 85h 
DEFC tLcapOAcute = 86h 
DEFC tLcapOGrave = 87h 
DEFC tLcapOCaret = 88h 
DEFC tLcapODier = 89h 
DEFC tLoAcute = 8Ah 
DEFC tLoGrave = 8Bh 
DEFC tLoCaret = 8Ch 
DEFC tLoDier = 8Dh 
DEFC tLcapUAcute = 8Eh 
DEFC tLcapUGrave = 8Fh 
DEFC tLcapUCaret = 90h 
DEFC tLcapUDier = 91h 
DEFC tLuAcute = 92h 
DEFC tLuGrave = 93h 
DEFC tLuCaret = 94h 
DEFC tLuDier = 95h 
DEFC tLcapCCed = 96h 
DEFC tLcCed = 97h 
DEFC tLcapNTilde = 98h 
DEFC tLnTilde = 99h 
DEFC tLaccent = 9Ah 
DEFC tLgrave = 9Bh 
DEFC tLdieresis = 9Ch 
DEFC tLquesDown = 9Dh 
DEFC tLexclamDown = 9Eh 
DEFC tLalpha = 9Fh 
DEFC tLbeta = 0a0h 
DEFC tLgamma = 0a1h 
DEFC tLcapDelta = 0a2h 
DEFC tLdelta = 0a3h 
DEFC tLepsilon = 0a4h 
DEFC tLlambda = 0a5h 
DEFC tLmu = 0a6h 
DEFC tLpi = 0a7h 
DEFC tLrho = 0a8h 
DEFC tLcapSigma = 0a9h 
;
;
DEFC tLphi = 0aBh 
DEFC tLcapOmega = 0aCh 
DEFC tLphat = 0aDh 
DEFC tLchi = 0aEh 
DEFC tLstatF = 0aFh 
;

DEFC tLa = 0b0h 
DEFC tLb = 0b1h 
DEFC tLc = 0b2h 
DEFC tLd = 0b3h 
DEFC tLsmalle = 0b4h 
DEFC tLf = 0b5h 
DEFC tLsmallg = 0b6h 
DEFC tLh = 0b7h 
DEFC tLi = 0b8h 
DEFC tLj = 0b9h 
DEFC tLk = 0bAh 
;

DEFC tLl = 0bCh 
DEFC tLm = 0bDh 
;tLn      EQU     0bEh		;i don't know why there are 2
DEFC tLo = 0bFh 
DEFC tLp = 0c0h 
DEFC tLq = 0c1h 
DEFC tLsmallr = 0c2h 
DEFC tLs = 0c3h 
DEFC tLsmallt = 0c4h 
DEFC tLu = 0c5h 
DEFC tLv = 0c6h 
DEFC tLw = 0c7h 
DEFC tLx = 0c8h 
DEFC tLy = 0c9h 
DEFC tLz = 0cAh 
DEFC tLsigma = 0cbh 
DEFC tLtau = 0cch 
DEFC tLcapIAcute = 0cdh 
;
;
DEFC tGarbagec = 0Ceh 
DEFC LastToken = 0Ceh ;tLAST TOKEN IN THIS VERSION...

;
;======================================================================
;           Data Type Equates                                                    
;======================================================================
;
DEFC RealObj = 0 
DEFC ListObj = 1 
DEFC MatObj = 2 
DEFC EquObj = 3 
DEFC StrngObj = 4 
DEFC ProgObj = 5 
DEFC ProtProgObj = 6 
DEFC PictObj = 7 
DEFC GDBObj = 8 
DEFC UnknownObj = 9 
DEFC UnknownEquObj = 0Ah 
DEFC NewEquObj = 0Bh 
DEFC CplxObj = 0Ch 
DEFC CListObj = 0Dh 
DEFC UndefObj = 0Eh 
DEFC WindowObj = 0Fh 
DEFC ZStoObj = 10h 
DEFC TblRngObj = 11h 
DEFC LCDObj = 12h 
DEFC BackupObj = 13h 
DEFC AppObj = 14h ;application, only used in menus/link

DEFC AppVarObj = 15h ;application variable

DEFC TempProgObj = 16h ;program, home deletes when finished

DEFC GroupObj = 17h ;group.

; 
;======================================================================
;           I/O equates                                                          
;======================================================================
;
DEFC D0D1_bits = 03h 
DEFC D0LD1L = 03h 
DEFC D0LD1H = 01h 
DEFC D0HD1L = 02h 
DEFC D0HD1H = 00h 
DEFC bport = 0 ; 4-BIT LINK PORT (I/O) 

;
;======================================================================
;	Interrupt equates
;======================================================================
;
DEFC iAll = 1011b 
DEFC intrptEnPort = 3 ; interrupt enable (in/out) 

;
;======================================================================
;	Memory paging equates
;======================================================================
;
DEFC memPageAPort = 6 ; memory page A (in/out)

;
;======================================================================
;           DEVICE CODES                                                       
;======================================================================
;
;
DEFC TI82DEV = 82h 
DEFC PC82DEV = 02h 
DEFC MAC82DEV = 12h 
;
DEFC TI83FDEV = 73h 
DEFC LINK83FDEV = 23h 
;
DEFC TI83DEV = 83h 
DEFC PC83DEV = 03h 
DEFC MAC83DEV = 13h 
;
DEFC TI85DEV = 95h ; DIFF THEN REAL 85 SO ME TALK

DEFC PC85DEV = 05h 
DEFC MAC85DEV = 15h 
;
DEFC TI73DEV = 74h ; Device x3 is always an 83

DEFC PC73DEV = 07h 
DEFC MAC73DEV = 17h 
;
	;TI83FDEV	EQU  73h
DEFC LINK73FDEV = 23h 
DEFC PC83FDEV = 23h 
;
;======================================================================
;           System Error Codes                                                  
;======================================================================
;
DEFC E_EDITF = 7 ;allow re-entering application

DEFC E_EDIT = 1<<E_EDITF 
DEFC E_Mask = 7Fh 

DEFC E_Overflow = 1+E_EDIT 
DEFC E_DivBy0 = 2+E_EDIT 
DEFC E_SingularMat = 3+E_EDIT 
DEFC E_Domain = 4+E_EDIT 
DEFC E_Increment = 5+E_EDIT 
DEFC E_Break = 6+E_EDIT 
DEFC E_NonReal = 7+E_EDIT 
DEFC E_Syntax = 8+E_EDIT 
DEFC E_DataType = 9+E_EDIT 
DEFC E_Argument = 10+E_EDIT 
DEFC E_DimMismatch = 11+E_EDIT 
DEFC E_Dimension = 12+E_EDIT 
DEFC E_Undefined = 13+E_EDIT 
DEFC E_Memory = 14+E_EDIT 
DEFC E_Invalid = 15+E_EDIT 
DEFC E_IllegalNest = 16+E_EDIT 
DEFC E_Bound = 17+E_EDIT 
DEFC E_GraphRange = 18+E_EDIT 
DEFC E_Zoom = 19+E_EDIT 
DEFC E_Label = 20 
DEFC E_Stat = 21 
DEFC E_Solver = 22+E_EDIT 
DEFC E_Singularity = 23+E_EDIT 
DEFC E_SignChange = 24+E_EDIT 
DEFC E_Iterations = 25+E_EDIT 
DEFC E_BadGuess = 26+E_EDIT 
DEFC E_StatPlot = 27 
DEFC E_TolTooSmall = 28+E_EDIT 
DEFC E_Reserved = 29+E_EDIT 
DEFC E_Mode = 30+E_EDIT 
DEFC E_LnkErr = 31+E_EDIT 
DEFC E_LnkMemErr = 32+E_EDIT 
DEFC E_LnkTransErr = 33+E_EDIT 
DEFC E_LnkDupErr = 34+E_EDIT 
DEFC E_LnkMemFull = 35+E_EDIT 
DEFC E_Unknown = 36+E_EDIT 

DEFC E_Scale = 37+E_EDIT 
DEFC E_IdNotFound = 38 
DEFC E_NoMode = 39+E_EDIT 
DEFC E_Validation = 40 
DEFC E_Length = 41+E_EDIT 
DEFC E_Application = 42+E_EDIT 
DEFC E_AppErr1 = 43+E_EDIT 
DEFC E_AppErr2 = 44+E_EDIT 
DEFC E_ExpiredApp = 45 
DEFC E_BadAddr = 46 
DEFC E_Archived = 47+E_EDIT 
DEFC E_Version = 48 
DEFC E_ArchFull = 49 
DEFC E_Variable = 50+E_EDIT 
DEFC E_Duplicate = 51+E_EDIT 
DEFC HigErrNum = 51 


; obsolete error numbers34              ;first LINK error
DEFC E_LinkIOChkSum = 34 
DEFC E_LinkIOTimeOut = 35 
DEFC E_LinkIOBusy = 36 
DEFC E_LinkIOVer = 37 

;
;======================================================================
;           EQUATES TO RAM LOCATIONS FOR STAT VARS 
;======================================================================
;
;
DEFC FPLEN = 9 ;Length of a floating-point number.

DEFC StatN = statVars 
DEFC XMean = StatN      + FPLEN 
DEFC SumX = XMean      + FPLEN 
DEFC SumXSqr = SumX       + FPLEN 
DEFC StdX = SumXSqr    + FPLEN 
DEFC StdPX = StdX       + FPLEN 
DEFC MinX = StdPX      + FPLEN 
DEFC MaxX = MinX       + FPLEN 
DEFC MinY = MaxX       + FPLEN 
DEFC MaxY = MinY       + FPLEN 
DEFC YMean = MaxY       + FPLEN 
DEFC SumY = YMean      + FPLEN 
DEFC SumYSqr = SumY       + FPLEN 
DEFC StdY = SumYSqr    + FPLEN 
DEFC StdPY = StdY       + FPLEN 
DEFC SumXY = StdPY      + FPLEN 
DEFC Corr = SumXY      + FPLEN 
DEFC MedX = Corr       + FPLEN 
DEFC Q1 = MedX       + FPLEN 
DEFC Q3 = Q1         + FPLEN 
DEFC QuadA = Q3         + FPLEN 
DEFC QuadB = QuadA      + FPLEN 
DEFC QuadC = QuadB      + FPLEN 
DEFC CubeD = QuadC      + FPLEN 
DEFC QuartE = CubeD      + FPLEN 
DEFC MedX1 = QuartE     + FPLEN 
DEFC MedX2 = MedX1      + FPLEN 
DEFC MedX3 = MedX2      + FPLEN 
DEFC MedY1 = MedX3      + FPLEN 
DEFC MedY2 = MedY1      + FPLEN 
DEFC MedY3 = MedY2      + FPLEN 
DEFC PStat = MedY3      + 2*FPLEN 
DEFC ZStat = PStat      + FPLEN 
DEFC TStat = ZStat      + FPLEN 
DEFC ChiStat = TStat      + FPLEN 
DEFC FStat = ChiStat    + FPLEN 
DEFC DF = FStat      + FPLEN 
DEFC Phat = DF         + FPLEN 
DEFC Phat1 = Phat       + FPLEN 
DEFC Phat2 = Phat1      + FPLEN 
DEFC MeanX1 = Phat2      + FPLEN 
DEFC StdX1 = MeanX1     + FPLEN 
DEFC StatN1 = StdX1      + FPLEN 
DEFC MeanX2 = StatN1     + FPLEN 
DEFC StdX2 = MeanX2     + FPLEN 
DEFC StatN2 = StdX2      + FPLEN 
DEFC StdXP2 = StatN2     + FPLEN 
DEFC SLower = StdXP2     + FPLEN 
DEFC SUpper = SLower     + FPLEN 
DEFC SStat = SUpper     + FPLEN 

DEFC F_DF = anovaf_vars 
DEFC F_SS = F_DF + FPLEN 
DEFC F_MS = F_SS + FPLEN 
DEFC E_DF = F_MS + FPLEN 
DEFC E_SS = E_DF + FPLEN 
DEFC E_MS = E_SS + FPLEN 

; [z88dk] .list  (directive SPASM-ng)
