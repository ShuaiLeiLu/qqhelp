// rea decompile_all
// name: FUN_0047e07c
// address: 0x47e07c
// body: available
// range: 0x47e07c-0x47e206 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x47e0a0 (push 0x47e207 followed by fs-segment stack chaining); handler 0x47e207 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047e07c(undefined4 param_1,int *param_2)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 unaff_ESI;
  int iVar4;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar5;
  undefined1 *local_30;
  undefined4 *local_2c;
  undefined4 local_28;
  undefined4 *local_24;
  undefined4 local_20;
  int *piVar6;
  char *local_10;
  int *local_c;
  undefined4 local_8;
  
  local_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = &DAT_00000005;
  do {
    local_10 = local_10 + -1;
  } while (local_10 != (char *)0x0);
  local_24 = (undefined4 *)&LAB_0047e207;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_2c = (undefined4 *)0x47e0ab;
  local_c = param_2;
  local_8 = param_1;
  FUN_0047dbb8(param_1);
  piVar6 = (int *)0x0;
  local_2c = (undefined4 *)0x47e0b8;
  iVar2 = (**(code **)(*local_c + 0x14))();
  if (-1 < iVar2 + -1) {
    iVar4 = 0;
    do {
      local_2c = (undefined4 *)0x47e0d3;
      (**(code **)(*local_c + 0xc))(local_c,iVar4,(int)register0x00000010 + -0x18);
      local_2c = (undefined4 *)0x47e0de;
      FUN_0040ca88(unaff_ESI,&local_10);
      if ((local_10 != (char *)0x0) && (*local_10 != ';')) {
        if (*local_10 == '[') {
          local_2c = (undefined4 *)0x47e104;
          iVar3 = FUN_0040559c(local_10);
          if (local_10[iVar3 + -1] == ']') {
            local_2c = (undefined4 *)0x47e120;
            FUN_0040583c(&local_10,1,1);
            local_2c = (undefined4 *)0x47e128;
            iVar3 = FUN_0040559c(local_10);
            local_2c = (undefined4 *)0x47e133;
            FUN_00405928(&local_10,iVar3 + -1);
            local_2c = (undefined4 *)0x47e13e;
            FUN_0040ca88(local_10,(int)register0x00000010 + -0x1c);
            local_2c = (undefined4 *)0x47e149;
            piVar6 = (int *)FUN_0047db48(local_8,unaff_EDI);
            goto LAB_0047e1dc;
          }
        }
        if (piVar6 != (int *)0x0) {
          local_2c = (undefined4 *)0x47e168;
          iVar3 = FUN_004058e0(&LAB_0047e220,local_10);
          if (iVar3 < 1) {
            local_2c = (undefined4 *)0x47e1dc;
            (**(code **)(*piVar6 + 0x38))(piVar6,local_10);
          }
          else {
            local_2c = &local_28;
            local_30 = (undefined1 *)0x47e182;
            FUN_004057fc(local_10,1,iVar3 + -1);
            local_2c = (undefined4 *)0x47e18d;
            FUN_0040ca88(local_28,&local_24);
            local_2c = local_24;
            local_30 = &LAB_0047e220;
            FUN_004057fc(local_10,iVar3 + 1,0x7fffffff,&local_30);
            FUN_0040ca88(local_30,&local_2c);
            puVar5 = local_2c;
            FUN_0040565c(&local_20,3);
            (**(code **)(*piVar6 + 0x38))(piVar6,local_20,*piVar6,puVar5);
          }
        }
      }
LAB_0047e1dc:
      iVar4 = iVar4 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  puVar1 = local_20;
  *in_FS_OFFSET = local_28;
  local_20 = &LAB_0047e20e;
  local_24 = (undefined4 *)0x47e1fe;
  FUN_00405300(&local_30,7,puVar1);
  local_24 = (undefined4 *)0x47e206;
  FUN_004052dc(&local_10);
  return;
}

