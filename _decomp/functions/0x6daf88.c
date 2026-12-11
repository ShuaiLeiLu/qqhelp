// rea decompile_all
// name: FUN_006daf88
// address: 0x6daf88
// body: available
// range: 0x6daf88-0x6db0a6 inclusive
// range: 0x6db0b1-0x6db0f1 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6dafad (push 0x6db0f2 followed by fs-segment stack chaining); handler 0x6db0f2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6dafbb (push 0x6db0a7 followed by fs-segment stack chaining); handler 0x6db0a7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006daf88(undefined4 param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  int *local_1c;
  int *local_18;
  undefined4 local_14;
  int local_10;
  int *local_c;
  undefined4 local_8;
  
  local_c = (int *)0x0;
  local_10 = 0;
  local_14 = 0;
  local_18 = (int *)0x0;
  local_1c = (int *)0x0;
  puStack_30 = (undefined1 *)0x6dafa2;
  local_8 = param_2;
  FUN_0040578c(param_2);
  puStack_34 = &LAB_006db0f2;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puStack_40 = &LAB_006db0a7;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00405b74(&local_14,local_8);
  FUN_005e5b04(local_14,&local_c);
  if (local_c != (int *)0x0) {
    iVar2 = (**(code **)(*local_c + 0x5c))(local_c,u_squareProduct_006db104);
    if (iVar2 != 0) {
      iVar2 = (**(code **)(*local_c + 0x5c))(local_c,u_squareProduct_006db104);
      iVar2 = *(int *)(iVar2 + 8);
      if (-1 < iVar2 + -1) {
        iVar4 = 0;
        do {
          uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_squareProduct_006db104);
          FUN_005ecadc(uVar3,iVar4,&local_18);
          uVar3 = (**(code **)(*local_18 + 0x34))(local_18,&DAT_006db124);
          local_10 = FUN_0070c0e4(*(undefined4 *)PTR_DAT_0078692c,uVar3);
          if (local_10 != 0) {
            uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_squareProduct_006db104);
            FUN_005ecadc(uVar3,iVar4,&local_1c);
            uVar3 = (**(code **)(*local_1c + 0x34))(local_1c,u_sale_coupon_006db130);
            *(undefined4 *)(local_10 + 8) = uVar3;
          }
          *(double *)(local_10 + 0x28) =
               (double)(*(int *)(local_10 + 8) * 0x3c) / (double)*(int *)(local_10 + 0x20);
          iVar4 = iVar4 + 1;
          iVar2 = iVar2 + -1;
        } while (iVar2 != 0);
      }
      puVar1 = puStack_3c;
      *in_FS_OFFSET = uStack_44;
      puStack_3c = (undefined1 *)0x6db0b9;
      FUN_00407300(&local_c,uStack_44,puVar1);
      goto LAB_006db0b9;
    }
  }
  *in_FS_OFFSET = uStack_44;
LAB_006db0b9:
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_006db0f9;
  puStack_34 = (undefined1 *)0x6db0d9;
  FUN_00405f54(&local_1c,PTR_DAT_005e53f8,2);
  puStack_34 = (undefined1 *)0x6db0e1;
  FUN_004059e8(&local_14);
  puStack_34 = (undefined1 *)0x6db0e9;
  FUN_00407300(&local_c);
  puStack_34 = (undefined1 *)0x6db0f1;
  FUN_004052dc(&local_8);
  return;
}

