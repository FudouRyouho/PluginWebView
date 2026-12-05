// Copyright (C) 2022 khanhas. All rights reserved.

#include "HostObjectRmAPI.h"
#include "plugin.h"

HostObjectRmAPI::HostObjectRmAPI(MeasureWebView* mwv)
    : plugin(mwv), rm(plugin->rm), skin((Skin*)RmGetSkin(rm))
{
}

void HostObjectRmAPI::Detach()
{
    plugin = nullptr;
    rm = nullptr;
    skin = nullptr;
}

STDMETHODIMP HostObjectRmAPI::GetMeasure(BSTR name, HostObjectMeasure** measureObj)
{
    if (!plugin || !skin)
    {
        return RPC_E_DISCONNECTED;
    }

    Measure* target = nullptr;
    for (auto m : skin->GetMeasures())
    {
        if (_wcsicmp(name, m->GetName()) == 0)
        {
            target = m;
            break;
        }
    }
    if (target == nullptr) {
        RmLog(LOG_ERROR, L"Cant find measure");
        if (measureObj)
        {
            *measureObj = nullptr;
        }
        return S_FALSE;
    }

    wil::com_ptr<HostObjectMeasure> host = Microsoft::WRL::Make<HostObjectMeasure>(plugin, target);
    host.copy_to(measureObj);
    return S_OK;
}

STDMETHODIMP HostObjectRmAPI::GetMeter(BSTR name, HostObjectMeter** meterObj)
{
    if (!plugin || !skin)
    {
        return RPC_E_DISCONNECTED;
    }

    Meter* target = nullptr;
    for (auto m : skin->GetMeters())
    {
        if (_wcsicmp(name, m->GetName()) == 0)
        {
            target = m;
            break;
        }
    }
    if (target == nullptr) {
        RmLog(LOG_ERROR, L"Cant find meter");
        if (meterObj)
        {
            *meterObj = nullptr;
        }
        return S_FALSE;
    }

    wil::com_ptr<HostObjectMeter> host = Microsoft::WRL::Make<HostObjectMeter>(plugin, target);
    host.copy_to(meterObj);
    return S_OK;
}

STDMETHODIMP HostObjectRmAPI::GetVariable(BSTR stringParameter, BSTR* stringResult)
{
    if (!rm)
    {
        return RPC_E_DISCONNECTED;
    }

    if (!stringResult)
    {
        return E_POINTER;
    }

    std::wstring name(stringParameter ? stringParameter : L"");
    name = L"#" + name + L"#";
    const WCHAR* replaced = RmReplaceVariables(rm, name.c_str());
    *stringResult = SysAllocString(replaced ? replaced : L"");

    return S_OK;
}

STDMETHODIMP HostObjectRmAPI::GetOption(BSTR optionName, BOOL replaceVariables, BSTR* stringResult)
{
    if (!rm)
    {
        return RPC_E_DISCONNECTED;
    }

    if (!stringResult)
    {
        return E_POINTER;
    }

    std::wstring name(optionName ? optionName : L"");
    const WCHAR* option = RmReadString(rm, name.c_str(), nullptr, replaceVariables);
    *stringResult = SysAllocString(option ? option : L"");

    return S_OK;
}

STDMETHODIMP HostObjectRmAPI::Bang(BSTR stringParameter)
{
    if (!rm)
    {
        return RPC_E_DISCONNECTED;
    }

    std::wstring bang(stringParameter ? stringParameter : L"");
    RmExecute(RmGetSkin(rm), bang.c_str());

    return S_OK;
}


STDMETHODIMP HostObjectRmAPI::Log(BSTR stringParameter)
{
    std::wstring message(stringParameter ? stringParameter : L"");
    RmLog(LOG_NOTICE, message.c_str());

    return S_OK;
}

STDMETHODIMP HostObjectRmAPI::GetTypeInfoCount(UINT* pctinfo)
{
    *pctinfo = 1;
    return S_OK;
}

STDMETHODIMP HostObjectRmAPI::GetTypeInfo(UINT iTInfo, LCID lcid, ITypeInfo** ppTInfo)
{
    if (0 != iTInfo || !plugin || !plugin->typeLib)
    {
        return TYPE_E_ELEMENTNOTFOUND;
    }
    return plugin->typeLib->GetTypeInfoOfGuid(__uuidof(IHostObjectRmAPI), ppTInfo);
}

STDMETHODIMP HostObjectRmAPI::GetIDsOfNames(
    REFIID riid, LPOLESTR* rgszNames, UINT cNames, LCID lcid, DISPID* rgDispId)
{
    wil::com_ptr<ITypeInfo> typeInfo;
    RETURN_IF_FAILED(GetTypeInfo(0, lcid, &typeInfo));
    return typeInfo->GetIDsOfNames(rgszNames, cNames, rgDispId);
}

STDMETHODIMP HostObjectRmAPI::Invoke(
    DISPID dispIdMember, REFIID riid, LCID lcid, WORD wFlags, DISPPARAMS* pDispParams,
    VARIANT* pVarResult, EXCEPINFO* pExcepInfo, UINT* puArgErr)
{
    wil::com_ptr<ITypeInfo> typeInfo;
    RETURN_IF_FAILED(GetTypeInfo(0, lcid, &typeInfo));
    return typeInfo->Invoke(
        this, dispIdMember, wFlags, pDispParams, pVarResult, pExcepInfo, puArgErr);
}
