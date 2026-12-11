// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /D_DLL /D_LIB /D_XTP_STATICLINK /I{headers}/../../../work/native-client/xtp-shadow /I{headers}/../../../tools/libs/xtp-11.2.2/Source /FICommon/XTPDLLExports.h /FIXTToolkitPro.h /I{headers}/../../../tools/libs/xtp-11.2.2/Source/Common
// RTTI slot 12 = MFC GetMessageMap (DECLARE_MESSAGE_MAP); original tail-calls the out-of-line GetThisMessageMap.
// Evidence: work/native-client/link/rtti-method-names.tsv; was STOPGAP local-class-name func_007052e0.
// Real class from XTP 11.2.2 headers; GetThisMessageMap is defined by the class message-map unit.
const AFX_MSGMAP* CXTPTabClientWnd::CSingleWorkspace::GetMessageMap() const
{
    return GetThisMessageMap();
}
