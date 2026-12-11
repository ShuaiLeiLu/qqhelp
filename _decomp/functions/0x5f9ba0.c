// rea decompile_all
// name: FUN_005f9ba0
// address: 0x5f9ba0
// body: available
// range: 0x5f9ba0-0x5f9e03 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005f9ba0(int *param_1,char *param_2,uint param_3,int param_4)

{
  char cVar1;
  int iVar2;
  
  param_4 = param_3 + param_4;
  if ((((param_3 < 0xe) || (*param_2 != 'J')) || (param_2[1] != 'F')) ||
     (((param_2[2] != 'I' || (param_2[3] != 'F')) || (param_2[4] != '\0')))) {
    if (((param_3 < 6) || (*param_2 != 'J')) ||
       ((param_2[1] != 'F' || (((param_2[2] != 'X' || (param_2[3] != 'X')) || (param_2[4] != '\0')))
        ))) {
      iVar2 = *param_1;
      *(undefined4 *)(iVar2 + 0x14) = 0x4d;
      *(int *)(iVar2 + 0x18) = param_4;
      (**(code **)(*param_1 + 4))(param_1,1);
    }
    else {
      cVar1 = param_2[5];
      if (cVar1 == '\x10') {
        iVar2 = *param_1;
        *(undefined4 *)(iVar2 + 0x14) = 0x6c;
        *(int *)(iVar2 + 0x18) = param_4;
        (**(code **)(*param_1 + 4))(param_1,1);
      }
      else if (cVar1 == '\x11') {
        iVar2 = *param_1;
        *(undefined4 *)(iVar2 + 0x14) = 0x6d;
        *(int *)(iVar2 + 0x18) = param_4;
        (**(code **)(*param_1 + 4))(param_1,1);
      }
      else if (cVar1 == '\x13') {
        iVar2 = *param_1;
        *(undefined4 *)(iVar2 + 0x14) = 0x6e;
        *(int *)(iVar2 + 0x18) = param_4;
        (**(code **)(*param_1 + 4))(param_1,1);
      }
      else {
        iVar2 = *param_1;
        *(undefined4 *)(iVar2 + 0x14) = 0x59;
        *(uint *)(iVar2 + 0x18) = (uint)(byte)param_2[5];
        *(int *)(iVar2 + 0x1c) = param_4;
        (**(code **)(*param_1 + 4))(param_1,1);
      }
    }
  }
  else {
    param_1[0x46] = 1;
    *(char *)(param_1 + 0x47) = param_2[5];
    *(char *)((int)param_1 + 0x11d) = param_2[6];
    *(char *)((int)param_1 + 0x11e) = param_2[7];
    *(ushort *)(param_1 + 0x48) = CONCAT11(param_2[8],param_2[9]);
    *(ushort *)((int)param_1 + 0x122) = CONCAT11(param_2[10],param_2[0xb]);
    if ((char)param_1[0x47] != '\x01') {
      iVar2 = *param_1;
      *(undefined4 *)(iVar2 + 0x14) = 0x77;
      *(uint *)(iVar2 + 0x18) = (uint)*(byte *)(param_1 + 0x47);
      *(uint *)(iVar2 + 0x1c) = (uint)*(byte *)((int)param_1 + 0x11d);
      (**(code **)(*param_1 + 4))(param_1,0xffffffff);
    }
    iVar2 = *param_1;
    *(uint *)(iVar2 + 0x18) = (uint)*(byte *)(param_1 + 0x47);
    *(uint *)(iVar2 + 0x1c) = (uint)*(byte *)((int)param_1 + 0x11d);
    *(uint *)(iVar2 + 0x20) = (uint)*(ushort *)(param_1 + 0x48);
    *(uint *)(iVar2 + 0x24) = (uint)*(ushort *)((int)param_1 + 0x122);
    *(uint *)(iVar2 + 0x28) = (uint)*(byte *)((int)param_1 + 0x11e);
    *(undefined4 *)(*param_1 + 0x14) = 0x57;
    (**(code **)(*param_1 + 4))(param_1,1);
    if (param_2[0xc] != '\0' || param_2[0xd] != '\0') {
      iVar2 = *param_1;
      *(undefined4 *)(iVar2 + 0x14) = 0x5a;
      *(uint *)(iVar2 + 0x18) = (uint)(byte)param_2[0xc];
      *(uint *)(iVar2 + 0x1c) = (uint)(byte)param_2[0xd];
      (**(code **)(*param_1 + 4))(param_1,1);
    }
    if (param_4 + -0xe != (uint)(byte)param_2[0xc] * (uint)(byte)param_2[0xd] * 3) {
      iVar2 = *param_1;
      *(undefined4 *)(iVar2 + 0x14) = 0x58;
      *(int *)(iVar2 + 0x18) = param_4 + -0xe;
      (**(code **)(*param_1 + 4))(param_1,1);
    }
  }
  return;
}

