// rea decompile_all
// name: FUN_00741d8c
// address: 0x741d8c
// body: available
// range: 0x741d8c-0x741f3b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x741db6 (push 0x74289d followed by fs-segment stack chaining); handler 0x74289d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x741e15 (push 0x74286a followed by fs-segment stack chaining); handler 0x74286a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x741e3c (push 0x741f3c followed by fs-segment stack chaining); handler 0x741f3c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00741d8c(int param_1,int *param_2)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  uint uVar5;
  int extraout_EDX;
  int extraout_EDX_00;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  float10 in_ST1;
  undefined8 uStack_64;
  undefined1 *puStack_5c;
  undefined4 uStack_58;
  undefined1 *puStack_54;
  undefined1 *puStack_50;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined4 local_34;
  undefined1 local_2d;
  undefined1 local_29;
  undefined1 local_21;
  undefined4 local_20;
  int local_1c;
  uint local_18;
  int local_14;
  int *local_10;
  int *local_c;
  undefined4 local_8;
  
  local_34 = 0;
  local_10 = (int *)0x0;
  puStack_44 = (undefined1 *)0x741dab;
  local_c = param_2;
  local_8 = param_1;
  FUN_00407374(param_2);
  puStack_48 = &LAB_0074289d;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  puStack_50 = (undefined1 *)0x741dc7;
  puStack_44 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(*local_c + 0xb0))(local_c,&local_34);
  puStack_50 = (undefined1 *)0x741dd7;
  FUN_00407318(local_8 + 0x238,local_34);
  local_18 = 0x7fffffff;
  local_1c = 0;
  local_2d = 0;
  puStack_50 = (undefined1 *)0x741dec;
  FUN_0040343c();
  puStack_50 = (undefined1 *)0x741df8;
  local_20 = FUN_0043dc14(0,8);
  local_29 = 0;
  puStack_50 = (undefined1 *)0x741e07;
  local_21 = FUN_00744780(local_8);
  puStack_54 = &LAB_0074286a;
  uStack_58 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_58;
  puStack_5c = (undefined1 *)0x741e2b;
  puStack_50 = (undefined1 *)((int)register0x00000010 + -4);
  iVar2 = (**(code **)(**(int **)(local_8 + 0x238) + 0x5c))
                    (*(int **)(local_8 + 0x238),u_tasks_007428b0);
  iVar2 = *(int *)(iVar2 + 8);
  uStack_64 = (double)CONCAT44(&LAB_00741f3c,*in_FS_OFFSET);
  *in_FS_OFFSET = &uStack_64;
  puStack_5c = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = iVar2;
  if (-1 < iVar2 + -1) {
    iVar6 = 0;
    puStack_5c = (undefined1 *)((int)register0x00000010 + -4);
    do {
      uVar3 = (**(code **)(**(int **)(local_8 + 0x238) + 0x5c))
                        (*(int **)(local_8 + 0x238),u_tasks_007428b0);
      FUN_005ecadc(uVar3,iVar6,&local_10);
      iVar4 = (**(code **)(*local_10 + 0x34))(local_10,u_status_007428c0);
      if (iVar4 == 1) {
        iVar4 = (**(code **)(*local_10 + 0x34))(local_10,u_special_007428d4);
        if (extraout_EDX != 0 || iVar4 != 0) {
          local_29 = 1;
          local_1c = local_1c + 1;
        }
      }
      else if (iVar4 == 5) {
        uVar5 = (**(code **)(*local_10 + 0x34))(local_10,u_abandontime_007428e8);
        if ((int)local_18 >> 0x1f == extraout_EDX_00) {
          if (uVar5 < local_18) {
LAB_00741ec8:
            local_18 = (**(code **)(*local_10 + 0x34))(local_10,u_abandontime_007428e8);
          }
        }
        else if (extraout_EDX_00 < (int)local_18 >> 0x1f) goto LAB_00741ec8;
      }
      iVar6 = iVar6 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  puVar1 = puStack_5c;
  *in_FS_OFFSET = (undefined4)uStack_64;
  puStack_5c = &LAB_00741f43;
  if (local_18 == 0x7fffffff) {
    uStack_64 = (double)CONCAT44(0x741f00,(undefined4)uStack_64);
    FUN_006cee98(PTR_DAT_006cc754);
    uStack_64 = (double)in_ST0;
    FUN_004ad71c();
    *(double *)(local_8 + 0x228) = (double)in_ST1;
  }
  else {
    uStack_64 = (double)(longlong)(int)(local_18 + 0x385);
    FUN_006cdb5c(PTR_DAT_006cc700,(int)(local_18 + 0x385) >> 0x1f,puVar1);
    *(double *)(local_8 + 0x228) = (double)in_ST0;
  }
  return;
}

