// rea decompile_all
// name: FUN_005e0a6c
// address: 0x5e0a6c
// body: available
// range: 0x5e0a6c-0x5e0c10 inclusive
// range: 0x5e0c18-0x5e0c66 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e0aa4 (push 0x5e0c67 followed by fs-segment stack chaining); handler 0x5e0c67 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e0ad6 (push 0x5e0c11 followed by fs-segment stack chaining); handler 0x5e0c11 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005e0a6c(int param_1,int param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 unaff_ESI;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar7;
  undefined1 *puVar8;
  undefined4 ****local_38;
  undefined4 local_34;
  undefined1 *local_30;
  undefined1 *local_2c;
  undefined4 **local_28;
  undefined1 *local_24;
  undefined4 local_20;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  iVar4 = 6;
  do {
    local_c = 0;
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  LOCK();
  UNLOCK();
  local_8 = 0;
  local_20 = (undefined1 *)0x5e0a91;
  FUN_00407374(0);
  local_20 = (undefined1 *)0x5e0a99;
  FUN_00407374(param_5);
  local_24 = &LAB_005e0c67;
  local_28 = (undefined4 **)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  if (param_2 == 0) {
    local_2c = (undefined1 *)0x5e0c2c;
    local_20 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_004052dc(param_4);
  }
  else {
    if ((*(byte *)(param_1 + 0x139) & 4) != 0) {
      local_2c = (undefined1 *)0x5e0ac8;
      local_20 = (undefined1 *)((int)register0x00000010 + -4);
      piVar1 = (int *)FUN_0040437c(PTR_PTR_00426744,1);
      local_30 = &LAB_005e0c11;
      local_34 = *in_FS_OFFSET;
      *in_FS_OFFSET = &local_34;
      local_38 = (undefined4 ****)0x5e0ae3;
      local_2c = (undefined1 *)((int)register0x00000010 + -4);
      (**(code **)(*piVar1 + 8))(piVar1,param_2);
      local_38 = (undefined4 ****)0x5e0aeb;
      iVar4 = (**(code **)(*piVar1 + 0x14))();
      if (-1 < iVar4 + -1) {
        local_c = 0;
        do {
          local_38 = (undefined4 ****)0x5e0b0d;
          (**(code **)(*piVar1 + 0xc))(piVar1,local_c,&local_10);
          local_38 = (undefined4 ****)0x5e0b15;
          uVar2 = FUN_0042b2b0(piVar1);
          local_38 = (undefined4 ****)0x5e0b1f;
          FUN_004054c4((int)register0x00000010 + -0x18,uVar2);
          iVar6 = 0;
          local_38 = (undefined4 ****)0x5e0b29;
          iVar3 = FUN_0040559c(local_10);
          uVar7 = iVar3 == 0;
          if (0 < iVar3) {
            iVar5 = 1;
            do {
              local_38 = (undefined4 ****)0x5e0b43;
              FUN_004054c4(&local_20,*(undefined1 *)(local_10 + -1 + iVar5));
              local_38 = (undefined4 ****)0x5e0b4e;
              FUN_004056e8(local_20,unaff_ESI);
              if ((bool)uVar7) {
                iVar6 = iVar5;
                break;
              }
              iVar5 = iVar5 + 1;
              iVar3 = iVar3 + -1;
              uVar7 = iVar3 == 0;
            } while (!(bool)uVar7);
          }
          if (iVar6 < 1) {
            local_38 = &local_38;
            FUN_005e071c(local_10,local_8,param_5);
            (**(code **)(*piVar1 + 0x20))(piVar1,local_c,local_38);
          }
          else {
            local_38 = (undefined4 ****)&local_28;
            FUN_0042a698(piVar1,local_c,&local_2c);
            FUN_005e071c(local_2c,local_8,param_5);
            FUN_0059aadc(piVar1,local_c,&local_34,&local_30,&DAT_005e0c80,local_28);
            FUN_005e071c(local_34,local_8,param_5);
            puVar8 = local_30;
            FUN_0040565c(&local_24,3);
            (**(code **)(*piVar1 + 0x20))(piVar1,local_c,local_24,puVar8);
          }
          local_c = local_c + 1;
          iVar4 = iVar4 + -1;
        } while (iVar4 != 0);
      }
      local_38 = (undefined4 ****)0x5e0bfb;
      FUN_005e09c4(piVar1,param_4);
      puVar8 = local_2c;
      *in_FS_OFFSET = local_34;
      local_2c = (undefined1 *)0x5e0c2c;
      local_30 = (undefined1 *)0x5e0c10;
      FUN_004043ac(piVar1,local_34,puVar8);
      return;
    }
    local_2c = (undefined1 *)0x5e0c22;
    local_20 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_005e09c4(param_2,param_4);
  }
  puVar8 = local_20;
  *in_FS_OFFSET = local_28;
  local_20 = &LAB_005e0c6e;
  local_24 = (undefined1 *)0x5e0c46;
  FUN_00405300(&local_38,7,puVar8);
  local_24 = (undefined1 *)0x5e0c4e;
  FUN_004052dc((int)register0x00000010 + -0x18);
  local_24 = (undefined1 *)0x5e0c56;
  FUN_004052dc(&local_10);
  local_24 = (undefined1 *)0x5e0c5e;
  FUN_00407300(&local_8);
  local_24 = (undefined1 *)0x5e0c66;
  FUN_00407300(&param_5);
  return;
}

