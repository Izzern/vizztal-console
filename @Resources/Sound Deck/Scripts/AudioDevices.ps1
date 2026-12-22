# AudioDevices.ps1
# Lists the output devices that are plugged in and turned on, or makes one of
# them the default output device. Used by the Sound Deck's device dropdown.
#
#   AudioDevices.ps1 -List         one line per device: <id><TAB><name><TAB><1 if default>
#   AudioDevices.ps1 -Set <id>     makes that device the default for sound and media
#
# Uses the Windows Core Audio API and the same "set default device" call as the
# Windows Sound control panel. Nothing is installed.

param(
    [switch]$List,
    [string]$Set
)

$ErrorActionPreference = 'Stop'
[Console]::OutputEncoding = [System.Text.Encoding]::UTF8

if (-not ('SoundDeck.AudioDevices' -as [type])) {
Add-Type -TypeDefinition @'
using System;
using System.Collections.Generic;
using System.Runtime.InteropServices;

namespace SoundDeck
{
    [ComImport, Guid("BCDE0395-E52F-467C-8E3D-C4579291692E")]
    class MMDeviceEnumeratorComObject { }

    [ComImport, Guid("870AF99C-171D-4F9E-AF0D-E63DF40C2BC9")]
    class PolicyConfigClientComObject { }

    [Guid("A95664D2-9614-4F35-A746-DE8DB63617E6"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
    interface IMMDeviceEnumerator
    {
        [PreserveSig] int EnumAudioEndpoints(int dataFlow, int stateMask, out IMMDeviceCollection devices);
        [PreserveSig] int GetDefaultAudioEndpoint(int dataFlow, int role, out IMMDevice endpoint);
    }

    [Guid("0BD7A1BE-7A1A-44DB-8397-CC5392387B5E"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
    interface IMMDeviceCollection
    {
        [PreserveSig] int GetCount(out int count);
        [PreserveSig] int Item(int index, out IMMDevice device);
    }

    [Guid("D666063F-1587-4E43-81F1-B948E807363F"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
    interface IMMDevice
    {
        [PreserveSig] int Activate(ref Guid iid, int clsCtx, IntPtr activationParams, [MarshalAs(UnmanagedType.IUnknown)] out object iface);
        [PreserveSig] int OpenPropertyStore(int access, out IPropertyStore store);
        [PreserveSig] int GetId([MarshalAs(UnmanagedType.LPWStr)] out string id);
        [PreserveSig] int GetState(out int state);
    }

    [Guid("886D8EEB-8CF2-4446-8D02-CDBA1DBDCF99"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
    interface IPropertyStore
    {
        [PreserveSig] int GetCount(out int count);
        [PreserveSig] int GetAt(int index, out PropertyKey key);
        [PreserveSig] int GetValue(ref PropertyKey key, out PropVariant value);
    }

    // Undocumented, but it is what the Sound control panel uses. Only
    // SetDefaultEndpoint is called; the others keep the method order.
    [Guid("F8679F50-850A-41CF-9C72-430F290290C8"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
    interface IPolicyConfig
    {
        [PreserveSig] int GetMixFormat();
        [PreserveSig] int GetDeviceFormat();
        [PreserveSig] int ResetDeviceFormat();
        [PreserveSig] int SetDeviceFormat();
        [PreserveSig] int GetProcessingPeriod();
        [PreserveSig] int SetProcessingPeriod();
        [PreserveSig] int GetShareMode();
        [PreserveSig] int SetShareMode();
        [PreserveSig] int GetPropertyValue();
        [PreserveSig] int SetPropertyValue();
        [PreserveSig] int SetDefaultEndpoint([MarshalAs(UnmanagedType.LPWStr)] string deviceId, int role);
        [PreserveSig] int SetEndpointVisibility();
    }

    [StructLayout(LayoutKind.Sequential)]
    struct PropertyKey
    {
        public Guid fmtid;
        public int pid;
    }

    // PROPVARIANT is 16 bytes on 32-bit Windows and 24 on 64-bit; the padding
    // field makes this at least as big on both.
    [StructLayout(LayoutKind.Explicit)]
    struct PropVariant
    {
        [FieldOffset(0)] public short vt;
        [FieldOffset(8)] public IntPtr pointer;
        [FieldOffset(16)] public IntPtr padding;
    }

    public static class AudioDevices
    {
        const int eRender = 0;
        const int DEVICE_STATE_ACTIVE = 1;
        const int VT_LPWSTR = 31;

        static string Name(IMMDevice device)
        {
            IPropertyStore store;
            if (device.OpenPropertyStore(0, out store) != 0) return "";
            // PKEY_Device_FriendlyName
            PropertyKey key = new PropertyKey { fmtid = new Guid("A45C254E-DF1C-4EFD-8020-67D146A850E0"), pid = 14 };
            PropVariant value;
            if (store.GetValue(ref key, out value) != 0 || value.vt != VT_LPWSTR) return "";
            return Marshal.PtrToStringUni(value.pointer) ?? "";
        }

        public static List<string> List()
        {
            var lines = new List<string>();
            var enumerator = (IMMDeviceEnumerator)new MMDeviceEnumeratorComObject();

            string defaultId = "";
            IMMDevice defaultDevice;
            if (enumerator.GetDefaultAudioEndpoint(eRender, 1, out defaultDevice) == 0)
                defaultDevice.GetId(out defaultId);

            IMMDeviceCollection devices;
            Marshal.ThrowExceptionForHR(enumerator.EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE, out devices));
            int count;
            devices.GetCount(out count);
            for (int i = 0; i < count; i++)
            {
                IMMDevice device;
                if (devices.Item(i, out device) != 0) continue;
                string id;
                device.GetId(out id);
                string name = Name(device).Replace("\t", " ");
                lines.Add(id + "\t" + name + "\t" + (id == defaultId ? "1" : "0"));
            }
            return lines;
        }

        public static void SetDefault(string id)
        {
            var policy = (IPolicyConfig)new PolicyConfigClientComObject();
            // eConsole (sounds) and eMultimedia (music and video), like the Sound control panel
            Marshal.ThrowExceptionForHR(policy.SetDefaultEndpoint(id, 0));
            Marshal.ThrowExceptionForHR(policy.SetDefaultEndpoint(id, 1));
        }
    }
}
'@
}

if ($Set) {
    [SoundDeck.AudioDevices]::SetDefault($Set)
}
elseif ($List) {
    [SoundDeck.AudioDevices]::List() | ForEach-Object { [Console]::Out.WriteLine($_) }
}
