// rea decompile_all
// name: FUN_004b7b48
// address: 0x4b7b48
// body: available
// range: 0x4b7b48-0x4b7d51 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4b7b74 (push 0x4b7d52 followed by fs-segment stack chaining); handler 0x4b7d52 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004b7b48(int param_1,undefined4 param_2,undefined4 param_3,undefined4 *param_4)

{
  undefined4 ***pppuVar1;
  undefined1 ***pppuVar2;
  byte bVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  uint extraout_EDX;
  int iVar7;
  undefined4 *in_FS_OFFSET;
  undefined4 local_3c;
  undefined4 **local_38;
  undefined4 ***local_34;
  undefined1 ***local_30;
  undefined4 ***local_2c;
  undefined4 **local_28;
  undefined4 **local_24;
  undefined1 ***local_20;
  int local_14;
  int local_10;
  undefined1 **appuStack_c [2];
  
  local_20 = appuStack_c + 2;
  iVar6 = 6;
  do {
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  LOCK();
  UNLOCK();
  local_24 = (undefined4 **)&LAB_004b7d52;
  local_28 = (undefined4 **)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_2c = (undefined4 ***)0x4b7b80;
  FUN_00405330(param_4,param_2);
  local_2c = (undefined4 ***)0x4b7b8d;
  bVar3 = FUN_004b7aac(param_1,1);
  if ((bVar3 & 1) == 0) {
    local_14 = 1;
    local_2c = (undefined4 ***)0x4b7ba9;
    iVar6 = FUN_0040559c(param_1);
    if (0 < iVar6) {
      iVar7 = 1;
      do {
        local_2c = (undefined4 ***)0x4b7bc3;
        iVar4 = FUN_004b7958(param_1,iVar7);
        bVar3 = (byte)(iVar4 + -1);
        if (bVar3 < 2) {
          local_2c = &local_20;
          local_30 = (undefined1 ***)0x4b7bdf;
          FUN_004057fc(*param_4,1,local_14 + -1);
          local_2c = (undefined4 ***)local_20;
          local_30 = (undefined1 ***)0x4b7bee;
          uVar5 = FUN_004b7b28(*(undefined1 *)(param_1 + -1 + iVar7));
          local_30 = (undefined1 ***)0x4b7bf8;
          FUN_004054c4(&local_24,uVar5);
          local_30 = (undefined1 ***)local_24;
          local_34 = &local_28;
          local_38 = (undefined4 **)0x4b7c06;
          iVar4 = FUN_0040559c(*param_4);
          local_38 = (undefined4 **)0x4b7c16;
          FUN_004057fc(*param_4,local_14,(iVar4 - local_14) + 1);
          local_34 = (undefined4 ***)local_28;
          local_38 = (undefined4 **)0x4b7c25;
          FUN_0040565c(param_4,3);
          local_14 = local_14 + 1;
        }
        else if ((byte)((char)iVar4 - 4U) < 2) {
          local_2c = (undefined4 ***)0x4b7c37;
          iVar4 = FUN_0040559c(*param_4,CONCAT31((int3)((uint)(iVar4 + -1) >> 8),bVar3 - 2));
          if (iVar4 < local_14) {
            local_2c = (undefined4 ***)0x4b7c47;
            FUN_004054c4(&local_2c,extraout_EDX & 0xffffff00);
            pppuVar1 = local_2c;
            local_2c = (undefined4 ***)0x4b7c51;
            FUN_004055a4(param_4,pppuVar1);
          }
          local_14 = local_14 + 1;
        }
        iVar7 = iVar7 + 1;
        iVar6 = iVar6 + -1;
      } while (iVar6 != 0);
    }
  }
  else {
    local_2c = (undefined4 ***)0x4b7c6a;
    local_14 = FUN_0040559c(*param_4);
    local_2c = (undefined4 ***)0x4b7c75;
    iVar6 = FUN_0040559c(param_1);
    if (-1 < iVar6 + -1) {
      local_10 = 0;
      do {
        local_2c = (undefined4 ***)0x4b7c91;
        iVar7 = FUN_0040559c(param_1);
        local_2c = (undefined4 ***)0x4b7ca0;
        iVar4 = FUN_004b7958(param_1,iVar7 - local_10);
        if ((byte)(iVar4 - 1U) < 2) {
          local_2c = &local_30;
          local_30 = (undefined1 ***)0x4b7cbb;
          FUN_004057fc(*param_4,1,local_14);
          local_2c = (undefined4 ***)local_30;
          local_30 = (undefined1 ***)0x4b7cca;
          uVar5 = FUN_004b7b28(*(undefined1 *)(param_1 + -1 + (iVar7 - local_10)));
          local_30 = (undefined1 ***)0x4b7cd4;
          FUN_004054c4(&local_34,uVar5);
          local_30 = (undefined1 ***)local_34;
          local_34 = &local_38;
          local_38 = (undefined4 **)0x4b7ce2;
          iVar7 = FUN_0040559c(*param_4);
          local_38 = (undefined4 **)0x4b7cf2;
          FUN_004057fc(*param_4,local_14 + 1,iVar7 - local_14);
          local_34 = (undefined4 ***)local_38;
          local_38 = (undefined4 **)0x4b7d01;
          FUN_0040565c(param_4,3);
        }
        else if ((byte)((char)iVar4 - 4U) < 2) {
          if (local_14 < 1) {
            local_2c = (undefined4 ***)0x4b7d1a;
            FUN_004054c4(&local_3c,iVar4 - 1U & 0xffffff00);
            local_2c = (undefined4 ***)0x4b7d26;
            FUN_004055e8(param_4,local_3c,*param_4);
          }
          else {
            local_14 = local_14 + -1;
          }
        }
        local_10 = local_10 + 1;
        iVar6 = iVar6 + -1;
      } while (iVar6 != 0);
    }
  }
  pppuVar2 = local_20;
  *in_FS_OFFSET = local_28;
  local_20 = (undefined1 ***)&LAB_004b7d59;
  local_24 = (undefined4 **)0x4b7d51;
  FUN_00405300(&local_3c,8,pppuVar2);
  return;
}

