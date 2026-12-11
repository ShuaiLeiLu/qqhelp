// rea decompile_all
// name: FUN_00402c04
// address: 0x402c04
// body: available
// range: 0x402c04-0x402ed1 inclusive
// range: 0x402ed9-0x402ede inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x402c5a (push 0x402ed2 followed by fs-segment stack chaining); handler 0x402ed2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00402c04(undefined4 *param_1)

{
  uint *puVar1;
  undefined4 uVar2;
  int iVar3;
  uint *puVar4;
  uint uVar5;
  bool bVar6;
  int iVar7;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined4 *local_1c;
  int *local_10;
  int local_c;
  int local_8;
  
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[6] = 0;
  param_1[7] = 0;
  param_1[8] = 0;
  param_1[9] = 0;
  if (DAT_007885c4 == '\0') {
    return;
  }
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  if (DAT_0078804d != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&DAT_007885cc);
  }
  uVar2 = FUN_00402be0(&DAT_007885ec);
  *param_1 = uVar2;
  uVar2 = FUN_00402be0(&DAT_007885fc);
  param_1[1] = uVar2;
  uVar2 = FUN_00402be0(&DAT_00788628);
  param_1[2] = uVar2;
  iVar3 = 0;
  iVar7 = 3;
  do {
    local_10 = *(int **)(DAT_00788624 + -0xc + iVar7 * 4);
    if (local_10 != (int *)0x0) {
      do {
        iVar3 = iVar3 + local_10[2];
        if (((*(int **)(*local_10 + 4) != local_10) || (*(int **)local_10[1] != local_10)) ||
           (local_10[2] < 0xc)) {
          DAT_007885c8 = 0xc;
          break;
        }
        local_10 = (int *)local_10[1];
      } while (*(int **)(DAT_00788624 + -0xc + iVar7 * 4) != local_10);
    }
    iVar7 = iVar7 + 1;
  } while (iVar7 != 0x401);
  param_1[5] = iVar3;
  iVar3 = 0;
  local_10 = DAT_00788610;
  do {
    if (local_10 == &DAT_0078860c) {
LAB_00402d49:
      param_1[6] = iVar3;
      uVar5 = DAT_0078861c;
      param_1[7] = DAT_0078861c;
      param_1[4] = param_1[5] + param_1[6] + uVar5;
      local_8 = 0;
      local_c = 0;
      param_1[8] = 0;
      bVar6 = false;
      for (local_1c = DAT_00788628; (undefined4 **)local_1c != &DAT_00788628;
          local_1c = (undefined4 *)*local_1c) {
        puVar1 = (uint *)local_1c[2];
        puVar4 = (uint *)(local_1c[3] + (int)puVar1);
        for (; puVar1 < puVar4; puVar1 = (uint *)((int)puVar1 + uVar5)) {
          if ((puVar1 == DAT_00788620) && (0 < (int)DAT_0078861c)) {
            local_8 = local_8 + DAT_0078861c;
            if (bVar6 != false) {
              DAT_007885c8 = 7;
            }
            bVar6 = false;
            uVar5 = DAT_0078861c;
          }
          else {
            if (bVar6 != ((*puVar1 & 1) != 0)) {
              DAT_007885c8 = 0xb;
            }
            if ((*puVar1 & 2) == 0) {
              if (((*(uint **)(*puVar1 + 4) != puVar1) || (*(uint **)puVar1[1] != puVar1)) ||
                 ((int)puVar1[2] < 0xc)) {
                DAT_007885c8 = 0xd;
              }
              uVar5 = puVar1[2];
              local_8 = local_8 + uVar5;
              bVar6 = true;
            }
            else {
              uVar5 = *puVar1 & 0x7ffffffc;
              if ((*puVar1 & 0x80000000) == 0) {
                local_c = local_c + (uVar5 - 4);
                param_1[8] = param_1[8] + 4;
              }
              else {
                param_1[8] = param_1[8] + uVar5;
                if (((uint *)local_1c[2] < puVar1) && ((uint *)((int)puVar1 + uVar5) < puVar4)) {
                  DAT_007885c8 = 9;
                }
              }
              bVar6 = false;
            }
          }
        }
      }
      if (param_1[4] != local_8) {
        DAT_007885c8 = 0xe;
      }
      param_1[3] = local_c;
      param_1[9] = DAT_007885c8;
      *in_FS_OFFSET = uStack_30;
      if (DAT_0078804d != '\0') {
        uStack_30 = 0x402ed1;
        LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_007885cc);
      }
      return;
    }
    if (((*(int **)(*local_10 + 4) != local_10) || (*(int **)local_10[1] != local_10)) ||
       (local_10[2] < 0xc)) {
      DAT_007885c8 = 0xc;
      goto LAB_00402d49;
    }
    iVar3 = iVar3 + local_10[2];
    local_10 = (int *)local_10[1];
  } while( true );
}

