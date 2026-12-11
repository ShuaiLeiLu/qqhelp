// rea decompile_all
// name: FUN_00728e84
// address: 0x728e84
// body: available
// range: 0x728e84-0x728fca inclusive
// range: 0x728fd5-0x729025 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x728eb0 (push 0x729026 followed by fs-segment stack chaining); handler 0x729026 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x728ec5 (push 0x728fcb followed by fs-segment stack chaining); handler 0x728fcb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00728e84(void)

{
  int *piVar1;
  undefined1 *puVar2;
  char cVar3;
  int iVar4;
  int extraout_EDX;
  int extraout_EDX_00;
  int iVar5;
  int *unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStack_34;
  undefined1 *local_30;
  undefined1 *local_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined4 local_20;
  int local_10;
  undefined1 local_c [4];
  undefined4 local_8;
  
  local_10 = 5;
  do {
    local_8 = 0;
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_20 = (undefined1 *)0x728ea5;
  FUN_00405e38(local_c + -0x10,PTR_DAT_005e580c);
  local_24 = &LAB_00729026;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_8 = 0;
  iVar5 = 0;
  local_30 = &LAB_00728fcb;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  local_2c = local_c + 8;
  local_20 = local_c + 8;
  cVar3 = FUN_005e5b6c(*(undefined4 *)(*(int *)(in_stack_00000004 + -0x10) + 0x310),local_c + -0x10)
  ;
  if (cVar3 != '\0') {
    do {
      (**(code **)(*unaff_ESI + 0x8c))(unaff_ESI,&local_20);
      FUN_005e5b04(local_20,local_c);
      FUN_00405564(&local_10,unaff_EDI);
      FUN_004055e8(&local_28,local_10,s__seed_num_00729040);
      FUN_00405b74(&local_24,local_28);
      piVar1 = *(int **)(*(int *)(in_stack_00000004 + -0x10) + 0x310);
      iVar4 = (**(code **)(*piVar1 + 0x34))(piVar1,local_24);
      if (extraout_EDX == 0) {
        if (iVar4 != 0) {
LAB_00728f45:
          FUN_004055e8(&local_30,local_10,s__croptype_00729054);
          FUN_00405b74(&local_2c,local_30);
          iVar4 = (**(code **)(**(int **)PTR_DAT_00786550 + 0x34))
                            (*(int **)PTR_DAT_00786550,local_2c);
          if (((extraout_EDX_00 == 0) && (iVar4 == 3)) &&
             (iVar4 = FUN_0040d250(local_10,9), iVar5 <= iVar4)) {
            local_8 = FUN_0040d250(local_10,9);
            iVar5 = FUN_0040d250(local_10,9);
          }
        }
      }
      else if (0 < extraout_EDX) goto LAB_00728f45;
      cVar3 = FUN_005e5c14(local_c + -0x10);
    } while (cVar3 != '\0');
    FUN_005e5c8c(local_c + -0x10);
  }
  puVar2 = local_20;
  *in_FS_OFFSET = uStack_34;
  *in_FS_OFFSET = local_28;
  local_20 = &LAB_0072902d;
  local_24 = (undefined1 *)0x728fea;
  FUN_004052dc(&local_30,local_28,puVar2);
  local_24 = (undefined1 *)0x728ff2;
  FUN_004059e8(&local_2c);
  local_24 = (undefined1 *)0x728ffa;
  FUN_004052dc(&local_28);
  local_24 = (undefined1 *)0x729007;
  FUN_00405a00(&local_24,2);
  local_24 = (undefined1 *)0x729015;
  FUN_00405f08(local_c + -0x10,PTR_DAT_005e580c);
  local_24 = (undefined1 *)0x72901d;
  FUN_004052dc(&local_10);
  local_24 = (undefined1 *)0x729025;
  FUN_00407300(local_c);
  return;
}

