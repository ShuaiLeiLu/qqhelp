// rea decompile_all
// name: FUN_005a8ae8
// address: 0x5a8ae8
// body: available
// range: 0x5a8ae8-0x5a8c3e inclusive
// range: 0x5a8c46-0x5a8dc5 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a8b12 (push 0x5a8dc6 followed by fs-segment stack chaining); handler 0x5a8dc6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a8bbe (push 0x5a8c3f followed by fs-segment stack chaining); handler 0x5a8c3f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x005a8b1b) */
/* WARNING: Removing unreachable block (ram,0x005a8b29) */
/* WARNING: Removing unreachable block (ram,0x005a8b2d) */
/* WARNING: Removing unreachable block (ram,0x005a8b36) */
/* WARNING: Removing unreachable block (ram,0x005a8c9c) */
/* WARNING: Removing unreachable block (ram,0x005a8cb1) */
/* WARNING: Removing unreachable block (ram,0x005a8cb7) */
/* WARNING: Removing unreachable block (ram,0x005a8cd8) */
/* WARNING: Removing unreachable block (ram,0x005a8ce0) */
/* WARNING: Removing unreachable block (ram,0x005a8cff) */
/* WARNING: Removing unreachable block (ram,0x005a8d09) */

void FUN_005a8ae8(int *param_1,char param_2,undefined4 param_3,char param_4)

{
  int *piVar1;
  undefined1 *puVar2;
  char cVar3;
  int iVar4;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *local_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined4 local_20;
  undefined1 auStack_12 [14];
  
  local_20 = auStack_12 + 0xe;
  iVar4 = 4;
  do {
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  LOCK();
  UNLOCK();
  local_24 = &LAB_005a8dc6;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_2c = (undefined1 *)0x5a8b48;
  (**(code **)(*param_1 + 0x74))(param_1,param_2,0);
  local_2c = (undefined1 *)0x5a8b50;
  cVar3 = (**(code **)(*param_1 + 0x60))();
  if (cVar3 == '\0') {
    if (param_2 != '\0') {
      local_2c = (undefined1 *)0x5a8d89;
      FUN_004077e0(PTR_PTR_00786aec,&local_2c);
      puVar2 = local_2c;
      local_2c = (undefined1 *)0x5a8d98;
      FUN_00594e4c(PTR_PTR_005a6e0c,1,puVar2);
      local_2c = (undefined1 *)0x5a8d9d;
      FUN_00404c50();
    }
  }
  else {
    do {
      local_2c = (undefined1 *)0x5a8b6b;
      cVar3 = (**(code **)(*param_1 + 0x8c))(param_1,0);
      if (cVar3 == '\0') {
        if (param_4 != '\0') {
          local_2c = (undefined1 *)0x5a8d45;
          FUN_004077e0(PTR_PTR_00786698,&local_28);
          local_2c = (undefined1 *)0x5a8d54;
          FUN_00594e4c(PTR_PTR_005a6a0c,1,local_28);
          local_2c = (undefined1 *)0x5a8d59;
          FUN_00404c50();
        }
        break;
      }
      if ((char)param_1[0x2b] == '\0') {
        if (param_2 != '\0') {
          local_2c = (undefined1 *)0x5a8c82;
          FUN_004077e0(PTR_PTR_00786aec,&local_20);
          local_2c = (undefined1 *)0x5a8c91;
          FUN_00594e4c(PTR_PTR_005a6e0c,1,local_20);
          local_2c = (undefined1 *)0x5a8c96;
          FUN_00404c50();
        }
      }
      else {
        local_2c = (undefined1 *)0x5a8b8b;
        cVar3 = (**(code **)(*param_1 + 0x60))();
        if (cVar3 != '\0') {
          local_2c = (undefined1 *)param_1[0x2f];
          puStack_30 = (undefined1 *)0x5a8bb0;
          FUN_00406a34(auStack_12 + -6,PTR_DAT_005952f4,1);
          puStack_30 = &LAB_005a8c3f;
          uStack_34 = *in_FS_OFFSET;
          *in_FS_OFFSET = &uStack_34;
          local_2c = auStack_12 + 0xe;
          iVar4 = (**(code **)(*param_1 + 0x58))(param_1,auStack_12 + -6);
          if (0 < iVar4) {
            FUN_00406a34(auStack_12 + -6,PTR_DAT_005952f4,1,iVar4);
            piVar1 = (int *)param_1[0x27];
            if (piVar1 != (int *)0x0) {
              (**(code **)(*piVar1 + 0x3c))(piVar1,auStack_12 + -6);
              FUN_00406858(unaff_EBX);
            }
            FUN_005a60b4(param_1[0x26],unaff_EBX,0xffffffff);
          }
          puVar2 = local_2c;
          *in_FS_OFFSET = uStack_34;
          local_2c = (undefined1 *)0x5a8c96;
          puStack_30 = (undefined1 *)0x5a8c3e;
          FUN_00406b60(auStack_12 + -6,PTR_DAT_005952f4,puVar2);
          return;
        }
        if (param_2 != '\0') {
          local_2c = (undefined1 *)0x5a8c59;
          FUN_004077e0(PTR_PTR_00786d70,auStack_12 + -10);
          local_2c = (undefined1 *)0x5a8c68;
          FUN_00594e4c(PTR_PTR_005a69ac,1,unaff_ESI);
          local_2c = (undefined1 *)0x5a8c6d;
          FUN_00404c50();
        }
      }
      *(undefined1 *)((int)param_1 + 0x89) = 1;
      local_2c = (undefined1 *)0x5a8d2d;
      (**(code **)(*param_1 + 0x74))(param_1,param_2,0);
      local_2c = (undefined1 *)0x5a8d6c;
      cVar3 = (**(code **)(*param_1 + 0x60))();
    } while (cVar3 != '\0');
  }
  puVar2 = local_20;
  *in_FS_OFFSET = local_28;
  local_20 = &LAB_005a8dcd;
  local_24 = (undefined1 *)0x5a8db7;
  FUN_00405300(&local_2c,5,puVar2);
  local_24 = (undefined1 *)0x5a8dc5;
  FUN_00406b60(auStack_12 + -6,PTR_DAT_005952f4);
  return;
}

