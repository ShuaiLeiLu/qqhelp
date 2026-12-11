// rea decompile_all
// name: FUN_00580878
// address: 0x580878
// body: available
// range: 0x580878-0x580ac3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00580878(int *param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  uint uVar4;
  int local_c;
  
  local_c = 0;
  if (param_1[0x21] < 1) {
    uVar3 = param_3 + 5;
    uVar4 = uVar3;
  }
  else {
    if (*(int *)(*param_1 + 0x2c) == 2) {
      uVar2 = FUN_00581010(param_1);
      *(undefined4 *)(*param_1 + 0x2c) = uVar2;
    }
    FUN_0057f7f0(param_1,param_1 + 0x2c6);
    FUN_0057f7f0(param_1,param_1 + 0x2c9);
    local_c = FUN_00580194(param_1);
    uVar3 = param_1[0x5aa] + 10U >> 3;
    uVar4 = param_1[0x5ab] + 10U >> 3;
    if (uVar4 <= uVar3) {
      uVar3 = uVar4;
    }
  }
  if ((uVar3 < param_3 + 4U) || (param_2 == 0)) {
    if ((param_1[0x22] == 4) || (uVar3 == uVar4)) {
      if (param_1[0x5af] < 0xe) {
        *(ushort *)(param_1 + 0x5ae) =
             *(ushort *)(param_1 + 0x5ae) | (short)param_4 + 2 << ((byte)param_1[0x5af] & 0x1f);
        param_1[0x5af] = param_1[0x5af] + 3;
      }
      else {
        *(ushort *)(param_1 + 0x5ae) =
             *(ushort *)(param_1 + 0x5ae) | (short)(param_4 + 2U) << ((byte)param_1[0x5af] & 0x1f);
        iVar1 = param_1[5];
        param_1[5] = param_1[5] + 1;
        *(char *)(param_1[2] + iVar1) = (char)param_1[0x5ae];
        iVar1 = param_1[5];
        param_1[5] = param_1[5] + 1;
        *(char *)(param_1[2] + iVar1) = (char)((uint)param_1[0x5ae] >> 8);
        *(short *)(param_1 + 0x5ae) =
             (short)((int)(param_4 + 2U & 0xffff) >> (0x10U - (char)param_1[0x5af] & 0x1f));
        param_1[0x5af] = param_1[0x5af] + -0xd;
      }
      FUN_00580b50(param_1,&DAT_0077c308,&DAT_0077c788);
    }
    else {
      if (param_1[0x5af] < 0xe) {
        *(ushort *)(param_1 + 0x5ae) =
             *(ushort *)(param_1 + 0x5ae) | (short)param_4 + 4 << ((byte)param_1[0x5af] & 0x1f);
        param_1[0x5af] = param_1[0x5af] + 3;
      }
      else {
        *(ushort *)(param_1 + 0x5ae) =
             *(ushort *)(param_1 + 0x5ae) | (short)(param_4 + 4U) << ((byte)param_1[0x5af] & 0x1f);
        iVar1 = param_1[5];
        param_1[5] = param_1[5] + 1;
        *(char *)(param_1[2] + iVar1) = (char)param_1[0x5ae];
        iVar1 = param_1[5];
        param_1[5] = param_1[5] + 1;
        *(char *)(param_1[2] + iVar1) = (char)((uint)param_1[0x5ae] >> 8);
        *(short *)(param_1 + 0x5ae) =
             (short)((int)(param_4 + 4U & 0xffff) >> (0x10U - (char)param_1[0x5af] & 0x1f));
        param_1[0x5af] = param_1[0x5af] + -0xd;
      }
      FUN_005801f8(param_1,param_1[0x2c7] + 1,param_1[0x2ca] + 1,local_c + 1);
      FUN_00580b50(param_1,param_1 + 0x25,param_1 + 0x262);
    }
  }
  else {
    FUN_005804f0(param_1,param_2,param_3,param_4);
  }
  FUN_0057f420(param_1);
  if (param_4 != 0) {
    FUN_00581118(param_1);
  }
  return;
}

