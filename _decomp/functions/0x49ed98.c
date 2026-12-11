// rea decompile_all
// name: FUN_0049ed98
// address: 0x49ed98
// body: available
// range: 0x49ed98-0x49ede9 inclusive
// range: 0x49ee22-0x49f2df inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_0049ed98(int *param_1,int param_2)

{
  byte bVar1;
  byte *pbVar2;
  int iVar3;
  int local_8;
  
  if ((((param_1 == (int *)0x0) || (param_1[7] == 0)) || (*param_1 == 0)) || (param_2 < 0)) {
    return -2;
  }
  local_8 = -5;
  do {
    switch(*(undefined4 *)param_1[7]) {
    case 0:
      if (param_1[1] == 0) {
        return local_8;
      }
      local_8 = 0;
      param_1[1] = param_1[1] + -1;
      param_1[2] = param_1[2] + 1;
      pbVar2 = (byte *)*param_1;
      *param_1 = *param_1 + 1;
      bVar1 = *pbVar2;
      *(uint *)(param_1[7] + 4) = (uint)bVar1;
      if ((bVar1 & 0xf) != 8) {
        *(undefined4 *)param_1[7] = 0xd;
        param_1[6] = (int)s_unknown_compression_method_0077740a;
        *(undefined4 *)(param_1[7] + 4) = 5;
        break;
      }
      if (*(uint *)(param_1[7] + 0x10) < (*(uint *)(param_1[7] + 4) >> 4) + 8) {
        *(undefined4 *)param_1[7] = 0xd;
        param_1[6] = (int)s_invalid_window_size_00777425;
        *(undefined4 *)(param_1[7] + 4) = 5;
        break;
      }
      *(undefined4 *)param_1[7] = 1;
    case 1:
      if (param_1[1] == 0) {
        return local_8;
      }
      local_8 = 0;
      param_1[1] = param_1[1] + -1;
      param_1[2] = param_1[2] + 1;
      pbVar2 = (byte *)*param_1;
      *param_1 = *param_1 + 1;
      if ((*(int *)(param_1[7] + 4) * 0x100 + (uint)*pbVar2) % 0x1f == 0) {
        if ((*pbVar2 & 0x20) != 0) {
          *(undefined4 *)param_1[7] = 2;
          goto switchD_0049ede3_caseD_2;
        }
        *(undefined4 *)param_1[7] = 7;
      }
      else {
        *(undefined4 *)param_1[7] = 0xd;
        param_1[6] = (int)s_incorrect_header_check_00777439;
        *(undefined4 *)(param_1[7] + 4) = 5;
      }
      break;
    case 2:
switchD_0049ede3_caseD_2:
      if (param_1[1] == 0) {
        return local_8;
      }
      local_8 = 0;
      param_1[1] = param_1[1] + -1;
      param_1[2] = param_1[2] + 1;
      pbVar2 = (byte *)*param_1;
      *param_1 = *param_1 + 1;
      *(uint *)(param_1[7] + 8) = (uint)*pbVar2 << 0x18;
      *(undefined4 *)param_1[7] = 3;
switchD_0049ede3_caseD_3:
      if (param_1[1] == 0) {
        return local_8;
      }
      local_8 = 0;
      param_1[1] = param_1[1] + -1;
      param_1[2] = param_1[2] + 1;
      pbVar2 = (byte *)*param_1;
      *param_1 = *param_1 + 1;
      *(int *)(param_1[7] + 8) = *(int *)(param_1[7] + 8) + (uint)*pbVar2 * 0x10000;
      *(undefined4 *)param_1[7] = 4;
switchD_0049ede3_caseD_4:
      if (param_1[1] == 0) {
        return local_8;
      }
      local_8 = 0;
      param_1[1] = param_1[1] + -1;
      param_1[2] = param_1[2] + 1;
      pbVar2 = (byte *)*param_1;
      *param_1 = *param_1 + 1;
      *(int *)(param_1[7] + 8) = *(int *)(param_1[7] + 8) + (uint)*pbVar2 * 0x100;
      *(undefined4 *)param_1[7] = 5;
switchD_0049ede3_caseD_5:
      if (param_1[1] == 0) {
        return local_8;
      }
      param_1[1] = param_1[1] + -1;
      param_1[2] = param_1[2] + 1;
      pbVar2 = (byte *)*param_1;
      *param_1 = *param_1 + 1;
      *(int *)(param_1[7] + 8) = *(int *)(param_1[7] + 8) + (uint)*pbVar2;
      param_1[0xc] = *(int *)(param_1[7] + 8);
      *(undefined4 *)param_1[7] = 6;
      return 2;
    case 3:
      goto switchD_0049ede3_caseD_3;
    case 4:
      goto switchD_0049ede3_caseD_4;
    case 5:
      goto switchD_0049ede3_caseD_5;
    case 6:
      *(undefined4 *)param_1[7] = 0xd;
      param_1[6] = (int)s_need_dictionary_00777450;
      *(undefined4 *)(param_1[7] + 4) = 0;
      return -2;
    case 7:
      iVar3 = FUN_004a3200(*(undefined4 *)(param_1[7] + 0x14),param_1,local_8);
      if (iVar3 == -3) {
        *(undefined4 *)param_1[7] = 0xd;
        *(undefined4 *)(param_1[7] + 4) = 0;
        local_8 = -3;
      }
      else {
        if (iVar3 != 1) {
          return iVar3;
        }
        local_8 = 0;
        FUN_004a3088(*(undefined4 *)(param_1[7] + 0x14),param_1,param_1[7] + 4);
        if (*(int *)(param_1[7] + 0xc) == 0) {
          *(undefined4 *)param_1[7] = 8;
          goto switchD_0049ede3_caseD_8;
        }
        *(undefined4 *)param_1[7] = 0xc;
      }
      break;
    case 8:
switchD_0049ede3_caseD_8:
      if (param_1[1] == 0) {
        return local_8;
      }
      local_8 = 0;
      param_1[1] = param_1[1] + -1;
      param_1[2] = param_1[2] + 1;
      pbVar2 = (byte *)*param_1;
      *param_1 = *param_1 + 1;
      *(uint *)(param_1[7] + 8) = (uint)*pbVar2 << 0x18;
      *(undefined4 *)param_1[7] = 9;
switchD_0049ede3_caseD_9:
      if (param_1[1] == 0) {
        return local_8;
      }
      local_8 = 0;
      param_1[1] = param_1[1] + -1;
      param_1[2] = param_1[2] + 1;
      pbVar2 = (byte *)*param_1;
      *param_1 = *param_1 + 1;
      *(int *)(param_1[7] + 8) = *(int *)(param_1[7] + 8) + (uint)*pbVar2 * 0x10000;
      *(undefined4 *)param_1[7] = 10;
switchD_0049ede3_caseD_a:
      if (param_1[1] == 0) {
        return local_8;
      }
      local_8 = 0;
      param_1[1] = param_1[1] + -1;
      param_1[2] = param_1[2] + 1;
      pbVar2 = (byte *)*param_1;
      *param_1 = *param_1 + 1;
      *(int *)(param_1[7] + 8) = *(int *)(param_1[7] + 8) + (uint)*pbVar2 * 0x100;
      *(undefined4 *)param_1[7] = 0xb;
switchD_0049ede3_caseD_b:
      if (param_1[1] == 0) {
        return local_8;
      }
      local_8 = 0;
      param_1[1] = param_1[1] + -1;
      param_1[2] = param_1[2] + 1;
      pbVar2 = (byte *)*param_1;
      *param_1 = *param_1 + 1;
      *(int *)(param_1[7] + 8) = *(int *)(param_1[7] + 8) + (uint)*pbVar2;
      if (*(int *)(param_1[7] + 4) == *(int *)(param_1[7] + 8)) {
        *(undefined4 *)param_1[7] = 0xc;
LAB_0049f2dc:
        return 1;
      }
      *(undefined4 *)param_1[7] = 0xd;
      param_1[6] = (int)s_incorrect_data_check_00777460;
      *(undefined4 *)(param_1[7] + 4) = 5;
      break;
    case 9:
      goto switchD_0049ede3_caseD_9;
    case 10:
      goto switchD_0049ede3_caseD_a;
    case 0xb:
      goto switchD_0049ede3_caseD_b;
    case 0xc:
      goto LAB_0049f2dc;
    case 0xd:
      return -3;
    default:
      return -2;
    }
  } while( true );
}

