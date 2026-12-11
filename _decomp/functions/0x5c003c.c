// rea decompile_all
// name: FUN_005c003c
// address: 0x5c003c
// body: available
// range: 0x5c003c-0x5c021e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c005d (push 0x5c021f followed by fs-segment stack chaining); handler 0x5c021f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005c003c(undefined4 param_1,undefined4 *param_2)

{
  char cVar1;
  char cVar2;
  undefined4 ***pppuVar3;
  undefined4 ******ppppppuVar4;
  int iVar5;
  undefined4 unaff_EBX;
  undefined1 *puVar6;
  undefined4 ******unaff_ESI;
  undefined4 *in_FS_OFFSET;
  undefined4 ******local_3c;
  undefined4 ******local_38;
  undefined4 ******local_34;
  undefined4 ******local_30;
  undefined4 ******local_2c;
  undefined4 uStack_28;
  undefined1 *local_24;
  undefined4 ****local_20;
  undefined4 local_1c;
  undefined4 *****local_c;
  undefined4 local_8;
  
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  iVar5 = 7;
  do {
    local_8 = (undefined4 *****)0x0;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_20 = (undefined4 ****)&LAB_005c021f;
  local_24 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  uStack_28 = (undefined1 *)0x5c0069;
  FUN_00405330(param_2,param_1);
  puVar6 = (undefined1 *)0x1;
  uStack_28 = (undefined1 *)0x5c0075;
  pppuVar3 = (undefined4 ***)FUN_0040559c(*param_2);
  uStack_28 = (undefined1 *)((uint)uStack_28 & 0xffffff);
  local_24 = (undefined1 *)0x1;
  if (0 < (int)pppuVar3) {
    do {
      local_2c = (undefined4 ******)0x5c0095;
      uStack_28 = puVar6;
      ppppppuVar4 = (undefined4 ******)FUN_005bee04(&DAT_005c0238,*param_2,pppuVar3);
      if (ppppppuVar4 == (undefined4 ******)0x0) break;
      local_30 = (undefined4 ******)0x5c00ae;
      local_2c = ppppppuVar4;
      iVar5 = FUN_005bed58(&DAT_005c0238,*param_2,pppuVar3);
      if (iVar5 == 0) {
        local_20 = (undefined4 ****)pppuVar3;
      }
      else {
        local_20 = (undefined4 ****)(iVar5 + -1);
      }
      local_30 = (undefined4 ******)&local_20;
      local_34 = (undefined4 ******)&local_8;
      local_38 = &local_c;
      local_3c = (undefined4 ******)((int)register0x00000010 + -0x10);
      cVar1 = FUN_005bfc10(*param_2,ppppppuVar4,&local_1c);
      if (cVar1 == '\0') {
        local_34 = (undefined4 ******)0x5c01d7;
        local_30 = ppppppuVar4;
        puVar6 = (undefined1 *)FUN_005bed58(&DAT_005c0238,*param_2,pppuVar3);
        if (puVar6 == (undefined1 *)0x0) break;
        uStack_28 = (undefined1 *)((uint)uStack_28 & 0xffffff);
      }
      else {
        cVar2 = '\0';
        local_30 = (undefined4 ******)0x5c00f5;
        cVar1 = FUN_005bfd80(local_c,unaff_EBX,&local_2c);
        if (cVar1 != '\0') {
          local_30 = (undefined4 ******)0x5c0107;
          cVar2 = FUN_005b0610(local_8,local_2c,(int)register0x00000010 + -0x14);
        }
        if (cVar2 == '\0') {
          puVar6 = (undefined1 *)((int)local_20 + 1);
        }
        else if (uStack_28._3_1_ == '\0') {
          local_30 = &local_38;
          local_34 = (undefined4 ******)0x5c017a;
          FUN_004057fc(*param_2,1,local_1c + -1);
          local_30 = local_38;
          local_38 = &local_3c;
          local_3c = (undefined4 ******)0x5c0194;
          local_34 = unaff_ESI;
          FUN_004057fc(*param_2,(undefined1 *)((int)local_20 + 1),0x7fffffff);
          local_38 = local_3c;
          local_3c = (undefined4 ******)0x5c01a3;
          FUN_0040565c(param_2,3);
          uStack_28 = (undefined1 *)0x5c01ab;
          iVar5 = FUN_0040559c(unaff_ESI);
          puVar6 = local_1c + iVar5;
        }
        else {
          local_30 = &local_30;
          local_34 = (undefined4 ******)0x5c012e;
          FUN_004057fc(*param_2,1,local_24 + -1);
          local_38 = &local_34;
          local_3c = (undefined4 ******)0x5c0148;
          local_34 = unaff_ESI;
          FUN_004057fc(*param_2,(undefined1 *)((int)local_20 + 1),0x7fffffff);
          local_38 = local_34;
          local_3c = (undefined4 ******)0x5c0157;
          FUN_0040565c(param_2,3);
          uStack_28 = (undefined1 *)0x5c015f;
          iVar5 = FUN_0040559c(unaff_ESI);
          puVar6 = local_24 + iVar5;
        }
        uStack_28 = (undefined1 *)0x5c01bd;
        pppuVar3 = (undefined4 ***)FUN_0040559c(*param_2);
        uStack_28 = (undefined1 *)CONCAT13(1,(undefined3)uStack_28);
        local_24 = puVar6;
      }
    } while ((int)puVar6 <= (int)pppuVar3);
  }
  puVar6 = local_1c;
  *in_FS_OFFSET = local_24;
  local_1c = &LAB_005c0226;
  local_20 = (undefined4 ****)0x5c0203;
  FUN_00405300(&local_3c,4,puVar6);
  local_20 = (undefined4 ****)0x5c0211;
  FUN_00406b60(&local_2c,PTR_DAT_005952f4);
  local_20 = (undefined4 ****)0x5c021e;
  FUN_00405300((int)register0x00000010 + -0x14,4);
  return;
}

