// rea decompile_all
// name: FUN_0055ecd4
// address: 0x55ecd4
// body: available
// range: 0x55ecd4-0x55eefe inclusive
// range: 0x55ef06-0x55ef5f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x55ed1b (push 0x55ef60 followed by fs-segment stack chaining); handler 0x55ef60 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x55edd9 (push 0x55eeff followed by fs-segment stack chaining); handler 0x55eeff lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0055ecd4(int param_1,int *param_2,char param_3,int *param_4)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar5;
  undefined4 uStack_1a0;
  undefined1 *puStack_19c;
  undefined1 *puStack_198;
  undefined4 uStack_194;
  undefined1 *puStack_190;
  undefined1 *puStack_18c;
  undefined4 local_17c;
  undefined4 local_178;
  undefined1 local_174 [8];
  uint local_16c;
  char *local_168;
  int local_1c;
  int *local_18;
  undefined4 local_14;
  undefined4 local_10;
  char local_9;
  undefined4 local_8;
  
  local_17c = 0;
  local_178 = 0;
  local_10 = 0;
  local_14 = 0;
  puStack_18c = (undefined1 *)0x55ed10;
  local_9 = param_3;
  local_8 = param_2;
  FUN_00405e38(local_174,PTR_DAT_0040ba18);
  puStack_190 = &LAB_0055ef60;
  uStack_194 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_194;
  puStack_198 = (undefined1 *)0x55ed25;
  puStack_18c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_004052dc(param_4);
  puStack_198 = (undefined1 *)0x55ed2f;
  FUN_0055eb08(param_1,&local_14);
  puStack_198 = (undefined1 *)0x55ed37;
  (**(code **)(*local_8 + 0x44))();
  puStack_198 = (undefined1 *)0x55ed43;
  local_18 = (int *)FUN_0040437c(PTR_PTR_00426744,1);
  puStack_198 = (undefined1 *)0x55ed4e;
  iVar3 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x40));
  if (0 < iVar3) {
    puStack_198 = (undefined1 *)0x55ed5a;
    iVar3 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x40));
    if (-1 < iVar3 + -1) {
      iVar4 = 0;
      local_1c = iVar3;
      do {
        puStack_198 = (undefined1 *)0x55ed6f;
        iVar3 = FUN_00568fec(*(undefined4 *)(param_1 + 0x40),iVar4);
        puStack_198 = (undefined1 *)0x55ed7a;
        (**(code **)(*local_18 + 0x38))(local_18,*(undefined4 *)(iVar3 + 0xc));
        if (*param_4 == 0) {
          puStack_198 = (undefined1 *)0x55ed89;
          iVar3 = FUN_00568fec(*(undefined4 *)(param_1 + 0x40),iVar4);
          puStack_198 = (undefined1 *)0x55ed93;
          FUN_00405330(param_4,*(undefined4 *)(iVar3 + 0xc));
        }
        iVar4 = iVar4 + 1;
        local_1c = local_1c + -1;
      } while (local_1c != 0);
    }
  }
  puStack_198 = (undefined1 *)0x55eda1;
  cVar2 = FUN_0055b380(local_14);
  if (cVar2 == '\0') {
    puStack_198 = (undefined1 *)0x55ef11;
    (**(code **)(*local_18 + 0x90))();
    puStack_198 = (undefined1 *)0x55ef1c;
    (**(code **)(*local_8 + 8))(local_8,local_18);
    puStack_198 = (undefined1 *)0x55ef24;
    FUN_00414340(&local_18);
    puVar1 = puStack_18c;
    *in_FS_OFFSET = uStack_194;
    puStack_18c = &LAB_0055ef67;
    puStack_190 = (undefined1 *)0x55ef41;
    FUN_00405300(&local_17c,2,puVar1);
    puStack_190 = (undefined1 *)0x55ef52;
    FUN_00405f08(local_174,PTR_DAT_0040ba18);
    puStack_190 = (undefined1 *)0x55ef5f;
    FUN_00405300(&local_14,2);
    return;
  }
  puStack_198 = (undefined1 *)0x55edb9;
  FUN_004055e8(&local_10,local_14,&DAT_0055ef78);
  puStack_198 = (undefined1 *)0x55edcc;
  iVar3 = FUN_0055b388(local_10,0x10,local_174);
  puStack_19c = &LAB_0055eeff;
  uStack_1a0 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1a0;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  do {
    if (iVar3 != 0) {
      *in_FS_OFFSET = uStack_1a0;
      puStack_198 = (undefined1 *)0x55ef06;
      puStack_19c = (undefined1 *)0x55eefe;
      FUN_0055b398(local_174,uStack_1a0,puVar1);
      return;
    }
    puStack_198 = puVar1;
    if (*local_168 != '.') {
      if (((local_9 == '\0') || (local_9 == '\x02')) && ((local_16c & 0x10) == 0x10)) {
        FUN_0040565c(&local_178,5);
        cVar2 = FUN_0040d7ec(local_178);
        if (cVar2 != '\0') {
          (**(code **)(*local_18 + 0x38))(local_18,local_168);
          if (*param_4 == 0) {
            FUN_00405330(param_4,local_168);
          }
          goto LAB_0055eed1;
        }
      }
      if (((byte)(local_9 - 1U) < 2) && (uVar5 = (local_16c & 0x10) == 0x10, !(bool)uVar5)) {
        FUN_0040db88(local_168,&local_17c);
        FUN_004056e8(local_17c,&DAT_0055efa8);
        if ((bool)uVar5) {
          FUN_0055abd8(1,local_168,&DAT_0055efb0,&local_10);
          (**(code **)(*local_18 + 0x38))(local_18,local_10);
          if (*param_4 == 0) {
            FUN_00405330(param_4,local_10);
          }
        }
      }
    }
LAB_0055eed1:
    iVar3 = FUN_0055b390(local_174);
    puVar1 = puStack_198;
  } while( true );
}

