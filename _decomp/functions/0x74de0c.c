// rea decompile_all
// name: FUN_0074de0c
// address: 0x74de0c
// body: available
// range: 0x74de0c-0x74df66 inclusive
// range: 0x74df71-0x74df86 inclusive
// range: 0x74df8e-0x74dfde inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74de43 (push 0x74dfdf followed by fs-segment stack chaining); handler 0x74dfdf lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74de56 (push 0x74df87 followed by fs-segment stack chaining); handler 0x74df87 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74de64 (push 0x74df67 followed by fs-segment stack chaining); handler 0x74df67 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0074de0c(undefined4 param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int *unaff_ESI;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar6;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *local_38;
  int *local_34;
  undefined1 *local_30;
  undefined1 *local_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined4 local_20;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  local_10 = 6;
  do {
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_20 = (undefined1 *)0x74de2a;
  local_8 = param_2;
  FUN_0040578c(param_2);
  local_20 = (undefined1 *)0x74de38;
  FUN_00405e38((int)register0x00000010 + -0x1c,PTR_DAT_005e580c);
  local_24 = &LAB_0074dfdf;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_c = 0;
  local_30 = &LAB_0074df87;
  local_34 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  puStack_3c = &LAB_0074df67;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  local_38 = (undefined1 *)((int)register0x00000010 + -4);
  local_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_20 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(**(int **)PTR_DAT_00786944 + 0x24))
            (*(int **)PTR_DAT_00786944,u_UpStarEffect_0074dff4,&local_20);
  cVar2 = FUN_005e5b6c(local_20,(int)register0x00000010 + -0x1c);
  puVar1 = local_2c;
  do {
    uVar6 = cVar2 == '\0';
    if ((bool)uVar6) {
      *in_FS_OFFSET = uStack_40;
      *in_FS_OFFSET = local_34;
      local_2c = (undefined1 *)0x74df8e;
      local_30 = (undefined1 *)0x74df86;
      FUN_005e5c8c((int)register0x00000010 + -0x1c,local_34,puVar1);
      return;
    }
    local_2c = puVar1;
    FUN_00405b74(&local_24,local_8);
    puVar1 = local_24;
    (**(code **)(*unaff_ESI + 0x4c))(unaff_ESI,&DAT_0074e014,&local_28);
    FUN_00405cb0(puVar1,local_28);
    if ((bool)uVar6) {
      (**(code **)(*unaff_ESI + 0x4c))(unaff_ESI,u_roomName_0074e020,&local_2c);
      FUN_00405564(&local_10,local_2c);
      iVar3 = (**(code **)(**(int **)PTR_DAT_00786944 + 0x5c))
                        (*(int **)PTR_DAT_00786944,u_roomName_0074e020);
      iVar3 = *(int *)(iVar3 + 8);
      if (-1 < iVar3 + -1) {
        iVar5 = 0;
        uVar6 = true;
        do {
          uVar4 = (**(code **)(**(int **)PTR_DAT_00786944 + 0x5c))
                            (*(int **)PTR_DAT_00786944,u_roomName_0074e020);
          FUN_005ecadc(uVar4,iVar5,&local_34);
          (**(code **)(*local_34 + 0x8c))(local_34,&local_30);
          puVar1 = local_30;
          FUN_00405b74(&local_38,local_10);
          FUN_00405cb0(puVar1,local_38);
          puVar1 = local_38;
          if ((bool)uVar6) {
            local_c = iVar5 + 1;
            *in_FS_OFFSET = uStack_40;
            local_38 = (undefined1 *)0x74df47;
            FUN_00404cfc(0,uStack_40,puVar1);
            puVar1 = local_20;
            *in_FS_OFFSET = local_28;
            local_20 = &LAB_0074dfe6;
            local_24 = (undefined1 *)0x74dfa3;
            FUN_004059e8(&local_38,local_28,puVar1);
            local_24 = (undefined1 *)0x74dfab;
            FUN_00407300(&local_34);
            local_24 = (undefined1 *)0x74dfb8;
            FUN_00405a00(&local_30,4);
            local_24 = (undefined1 *)0x74dfc0;
            FUN_00407300(&local_20);
            local_24 = (undefined1 *)0x74dfce;
            FUN_00405f08((int)register0x00000010 + -0x1c,PTR_DAT_005e580c);
            local_24 = (undefined1 *)0x74dfd6;
            FUN_004052dc(&local_10);
            local_24 = (undefined1 *)0x74dfde;
            FUN_004052dc(&local_8);
            return;
          }
          iVar5 = iVar5 + 1;
          iVar3 = iVar3 + -1;
          uVar6 = iVar3 == 0;
        } while (!(bool)uVar6);
      }
    }
    cVar2 = FUN_005e5c14((int)register0x00000010 + -0x1c);
    puVar1 = local_2c;
  } while( true );
}

