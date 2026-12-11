// rea decompile_all
// name: FUN_004cc3e8
// address: 0x4cc3e8
// body: available
// range: 0x4cc3e8-0x4cc5e7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004cc3e8(int *param_1,char param_2,undefined1 param_3,undefined4 param_4,undefined4 param_5
                 )

{
  int iVar1;
  char cVar2;
  undefined1 uVar3;
  undefined4 uVar4;
  undefined1 *puVar5;
  undefined1 local_28 [16];
  undefined1 local_18 [10];
  undefined4 local_e;
  int local_a;
  undefined1 local_6;
  char local_5;
  
  local_6 = param_3;
  local_5 = param_2;
  if ((*(char *)((int)param_1 + 0x24f) == '\x02') && (param_1[0x95] != 0)) {
    FUN_00407b80(param_5,param_4,local_18);
    puVar5 = local_18;
    FUN_00407b64(param_1[0x12] + -0x10,0,param_1[0x12],local_28,param_1[0x13]);
    cVar2 = FUN_00407b88(local_28,puVar5);
    if (cVar2 != '\0') {
      FUN_00407b80(0,0,local_18);
      FUN_00459cc8(param_1,local_18,&local_e);
      *(undefined1 *)(param_1 + 0xa2) = 1;
      FUN_0056d9ec(param_1[0x86],0);
      if ((*(int *)PTR_DAT_00786e3c != 0) && (*(char *)(*(int *)PTR_DAT_00786e3c + 0x3c) != '\0')) {
        FUN_00520fcc(*(undefined4 *)(*(int *)PTR_DAT_00786e3c + 0x44),param_1[0x95],1);
      }
      (**(code **)(*(int *)param_1[0x95] + 0x40))
                ((int *)param_1[0x95],local_e,local_a + param_1[0x13]);
      *(undefined1 *)(param_1 + 0xa2) = 0;
      FUN_0056d9ec(param_1[0x86],0);
      return;
    }
  }
  cVar2 = FUN_0056e41c(param_1[0x86],0);
  if (((cVar2 != '\0') && (cVar2 = (**(code **)(*param_1 + 0x50))(), cVar2 != '\0')) &&
     ((*(byte *)(param_1 + 7) & 0x10) == 0)) {
    *(undefined1 *)(param_1[0x86] + 0x28) = 0;
    if ((local_5 == '\0') && (*PTR_PTR_007873b8 == '\0')) {
      *PTR_DAT_007876f8 = *(undefined1 *)(*(int *)PTR_DAT_007870d0 + 0x88);
      FUN_0047afc4(*(undefined4 *)PTR_DAT_007870d0,0);
      *PTR_PTR_007873b8 = 1;
    }
    *(undefined1 *)(param_1 + 0x87) = 1;
    if ((local_5 == '\0') && (cVar2 = FUN_004cc000(param_1), cVar2 == '\0')) {
      *(undefined1 *)((int)param_1 + 0x21e) = 1;
      uVar3 = FUN_0056d954(param_1[0x86]);
      iVar1 = param_1[0x86];
      *(undefined1 *)(iVar1 + 0x28) = uVar3;
      *(undefined1 *)(iVar1 + 0x80) = 0;
      uVar4 = FUN_004ff0fc(2,(char)param_1[0x8f],0);
      FUN_004ff204(param_1 + 0x8e,iVar1,1,1,uVar4);
    }
    if (*PTR_PTR_007873b8 != '\0') {
      FUN_0047afc4(*(undefined4 *)PTR_DAT_007870d0,*PTR_DAT_007876f8);
      *PTR_PTR_007873b8 = 0;
    }
  }
  FUN_0045b7a4(param_1,local_5,local_6,param_4,param_5);
  return;
}

