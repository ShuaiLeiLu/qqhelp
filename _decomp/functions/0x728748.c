// rea decompile_all
// name: FUN_00728748
// address: 0x728748
// body: available
// range: 0x728748-0x7288e7 inclusive
// range: 0x7288f2-0x728962 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x728774 (push 0x728963 followed by fs-segment stack chaining); handler 0x728963 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x728789 (push 0x7288e8 followed by fs-segment stack chaining); handler 0x7288e8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00728748(void)

{
  int *piVar1;
  undefined4 uVar2;
  undefined1 *puVar3;
  char cVar4;
  int iVar5;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  uint uVar6;
  int *unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 local_40;
  uint local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined1 *local_30;
  undefined1 *local_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined4 local_20;
  int local_10;
  undefined1 local_c [4];
  undefined4 local_8;
  
  local_10 = 7;
  do {
    local_8 = 0;
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_20 = (undefined1 *)0x728769;
  FUN_00405e38(local_c + -0x10,PTR_DAT_005e580c);
  local_24 = &LAB_00728963;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_8 = 0;
  uVar6 = 0;
  local_30 = &LAB_007288e8;
  local_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  local_38 = 0x7287a0;
  local_2c = local_c + 8;
  local_20 = local_c + 8;
  cVar4 = FUN_005e5b6c(*(undefined4 *)(*(int *)(in_stack_00000004 + -0x10) + 0x310),local_c + -0x10)
  ;
  if (cVar4 != '\0') {
    do {
      local_38 = 0x7287b6;
      (**(code **)(*unaff_ESI + 0x8c))(unaff_ESI,&local_20);
      local_38 = 0x7287c1;
      FUN_005e5b04(local_20,local_c);
      local_38 = 0x7287cc;
      FUN_00405564(&local_10,unaff_EDI);
      local_38 = 0x7287dc;
      FUN_004055e8(&local_28,local_10,s__seed_num_0072897c);
      local_38 = 0x7287e7;
      FUN_00405b74(&local_24,local_28);
      piVar1 = *(int **)(*(int *)(in_stack_00000004 + -0x10) + 0x310);
      local_38 = 0x7287fb;
      iVar5 = (**(code **)(*piVar1 + 0x34))(piVar1,local_24);
      if (extraout_EDX == 0) {
        if (iVar5 != 0) {
LAB_00728810:
          local_38 = 0x728820;
          FUN_004055e8(&local_30,local_10,s__croptype_00728990);
          local_38 = 0x72882b;
          FUN_00405b74(&local_2c,local_30);
          local_38 = 0x72883a;
          iVar5 = (**(code **)(**(int **)PTR_DAT_00786550 + 0x34))
                            (*(int **)PTR_DAT_00786550,local_2c);
          if ((extraout_EDX_00 == 0) && (iVar5 == 2)) {
            local_38 = 0x728858;
            FUN_004055e8(&local_38,local_10,s__addNum_007289a4);
            uVar2 = local_38;
            local_38 = 0x728863;
            FUN_00405b74(&local_34,uVar2);
            local_38 = 0x728872;
            local_3c = (**(code **)(**(int **)PTR_DAT_00786550 + 0x34))
                                 (*(int **)PTR_DAT_00786550,local_34);
            if ((int)uVar6 >> 0x1f == extraout_EDX_01) {
              if (uVar6 <= local_3c) {
LAB_0072888a:
                local_38 = 0x728897;
                local_8 = FUN_0040d250(local_10,4);
                local_38 = 0x7288aa;
                FUN_004055e8(&local_40,local_10,s__addNum_007289a4);
                local_38 = 0x7288b5;
                FUN_00405b74(&local_3c,local_40);
                local_38 = 0x7288c4;
                uVar6 = (**(code **)(**(int **)PTR_DAT_00786550 + 0x34))
                                  (*(int **)PTR_DAT_00786550,local_3c);
              }
            }
            else if ((int)uVar6 >> 0x1f <= extraout_EDX_01) goto LAB_0072888a;
          }
        }
      }
      else if (0 < extraout_EDX) goto LAB_00728810;
      local_38 = 0x7288ce;
      cVar4 = FUN_005e5c14(local_c + -0x10);
    } while (cVar4 != '\0');
    local_38 = 0x7288de;
    FUN_005e5c8c(local_c + -0x10);
  }
  puVar3 = local_20;
  *in_FS_OFFSET = local_34;
  *in_FS_OFFSET = local_28;
  local_20 = &LAB_0072896a;
  local_24 = (undefined1 *)0x728907;
  FUN_004052dc(&local_40,local_28,puVar3);
  local_24 = (undefined1 *)0x72890f;
  FUN_004059e8(&local_3c);
  local_24 = (undefined1 *)0x728917;
  FUN_004052dc(&local_38);
  local_24 = (undefined1 *)0x72891f;
  FUN_004059e8(&local_34);
  local_24 = (undefined1 *)0x728927;
  FUN_004052dc(&local_30);
  local_24 = (undefined1 *)0x72892f;
  FUN_004059e8(&local_2c);
  local_24 = (undefined1 *)0x728937;
  FUN_004052dc(&local_28);
  local_24 = (undefined1 *)0x728944;
  FUN_00405a00(&local_24,2);
  local_24 = (undefined1 *)0x728952;
  FUN_00405f08(local_c + -0x10,PTR_DAT_005e580c);
  local_24 = (undefined1 *)0x72895a;
  FUN_004052dc(&local_10);
  local_24 = (undefined1 *)0x728962;
  FUN_00407300(local_c);
  return;
}

