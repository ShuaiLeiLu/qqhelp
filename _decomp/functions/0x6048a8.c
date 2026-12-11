// rea decompile_all
// name: FUN_006048a8
// address: 0x6048a8
// body: available
// range: 0x6048a8-0x6048f1 inclusive
// range: 0x60492a-0x604c73 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_006048a8(int *param_1,int param_2)

{
  byte bVar1;
  byte *pbVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  
  if (((param_1 == (int *)0x0) || (param_1[7] == 0)) || (*param_1 == 0)) {
    return -2;
  }
  iVar5 = -5;
  if (param_2 != 4) {
    iVar5 = 0;
  }
  iVar4 = -5;
  do {
    switch(*(undefined4 *)param_1[7]) {
    case 0:
      if (param_1[1] == 0) {
        return iVar4;
      }
      param_1[1] = param_1[1] + -1;
      param_1[2] = param_1[2] + 1;
      pbVar2 = (byte *)*param_1;
      *param_1 = *param_1 + 1;
      bVar1 = *pbVar2;
      puVar3 = (undefined4 *)param_1[7];
      puVar3[1] = (uint)bVar1;
      if ((bVar1 & 0xf) != 8) {
        *puVar3 = 0xd;
        param_1[6] = (int)s_unknown_compression_method_00783dee;
        *(undefined4 *)(param_1[7] + 4) = 5;
        iVar4 = iVar5;
        break;
      }
      puVar3 = (undefined4 *)param_1[7];
      if ((uint)puVar3[4] < ((uint)puVar3[1] >> 4) + 8) {
        *puVar3 = 0xd;
        param_1[6] = (int)s_invalid_window_size_00783e09;
        *(undefined4 *)(param_1[7] + 4) = 5;
        iVar4 = iVar5;
        break;
      }
      *(undefined4 *)param_1[7] = 1;
      iVar4 = iVar5;
    case 1:
      if (param_1[1] == 0) {
        return iVar4;
      }
      param_1[1] = param_1[1] + -1;
      param_1[2] = param_1[2] + 1;
      pbVar2 = (byte *)*param_1;
      *param_1 = *param_1 + 1;
      if ((((undefined4 *)param_1[7])[1] * 0x100 + (uint)*pbVar2) % 0x1f == 0) {
        if ((*pbVar2 & 0x20) != 0) {
          *(undefined4 *)param_1[7] = 2;
          iVar4 = iVar5;
          goto switchD_006048eb_caseD_2;
        }
        *(undefined4 *)param_1[7] = 7;
        iVar4 = iVar5;
      }
      else {
        *(undefined4 *)param_1[7] = 0xd;
        param_1[6] = (int)s_incorrect_header_check_00783e1d;
        *(undefined4 *)(param_1[7] + 4) = 5;
        iVar4 = iVar5;
      }
      break;
    case 2:
switchD_006048eb_caseD_2:
      if (param_1[1] == 0) {
        return iVar4;
      }
      param_1[1] = param_1[1] + -1;
      param_1[2] = param_1[2] + 1;
      pbVar2 = (byte *)*param_1;
      *param_1 = *param_1 + 1;
      puVar3 = (undefined4 *)param_1[7];
      puVar3[2] = (uint)*pbVar2 << 0x18;
      *puVar3 = 3;
      iVar4 = iVar5;
switchD_006048eb_caseD_3:
      if (param_1[1] == 0) {
        return iVar4;
      }
      param_1[1] = param_1[1] + -1;
      param_1[2] = param_1[2] + 1;
      pbVar2 = (byte *)*param_1;
      *param_1 = *param_1 + 1;
      *(int *)(param_1[7] + 8) = *(int *)(param_1[7] + 8) + (uint)*pbVar2 * 0x10000;
      *(undefined4 *)param_1[7] = 4;
      iVar4 = iVar5;
switchD_006048eb_caseD_4:
      if (param_1[1] == 0) {
        return iVar4;
      }
      param_1[1] = param_1[1] + -1;
      param_1[2] = param_1[2] + 1;
      pbVar2 = (byte *)*param_1;
      *param_1 = *param_1 + 1;
      *(int *)(param_1[7] + 8) = *(int *)(param_1[7] + 8) + (uint)*pbVar2 * 0x100;
      *(undefined4 *)param_1[7] = 5;
      iVar4 = iVar5;
switchD_006048eb_caseD_5:
      if (param_1[1] == 0) {
        return iVar4;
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
      goto switchD_006048eb_caseD_3;
    case 4:
      goto switchD_006048eb_caseD_4;
    case 5:
      goto switchD_006048eb_caseD_5;
    case 6:
      *(undefined4 *)param_1[7] = 0xd;
      param_1[6] = (int)s_need_dictionary_00783e34;
      *(undefined4 *)(param_1[7] + 4) = 0;
      return -2;
    case 7:
      iVar4 = FUN_006056f8(*(undefined4 *)(param_1[7] + 0x14),param_1,iVar4);
      if (iVar4 == -3) {
        puVar3 = (undefined4 *)param_1[7];
        *puVar3 = 0xd;
        puVar3[1] = 0;
        iVar4 = -3;
      }
      else {
        if (iVar4 == 0) {
          iVar4 = iVar5;
        }
        if (iVar4 != 1) {
          return iVar4;
        }
        FUN_006055fc(*(undefined4 *)(param_1[7] + 0x14),param_1,param_1[7] + 4);
        if (((undefined4 *)param_1[7])[3] == 0) {
          *(undefined4 *)param_1[7] = 8;
          iVar4 = iVar5;
          goto switchD_006048eb_caseD_8;
        }
        *(undefined4 *)param_1[7] = 0xc;
        iVar4 = iVar5;
      }
      break;
    case 8:
switchD_006048eb_caseD_8:
      if (param_1[1] == 0) {
        return iVar4;
      }
      param_1[1] = param_1[1] + -1;
      param_1[2] = param_1[2] + 1;
      pbVar2 = (byte *)*param_1;
      *param_1 = *param_1 + 1;
      puVar3 = (undefined4 *)param_1[7];
      puVar3[2] = (uint)*pbVar2 << 0x18;
      *puVar3 = 9;
      iVar4 = iVar5;
switchD_006048eb_caseD_9:
      if (param_1[1] == 0) {
        return iVar4;
      }
      param_1[1] = param_1[1] + -1;
      param_1[2] = param_1[2] + 1;
      pbVar2 = (byte *)*param_1;
      *param_1 = *param_1 + 1;
      *(int *)(param_1[7] + 8) = *(int *)(param_1[7] + 8) + (uint)*pbVar2 * 0x10000;
      *(undefined4 *)param_1[7] = 10;
      iVar4 = iVar5;
switchD_006048eb_caseD_a:
      if (param_1[1] == 0) {
        return iVar4;
      }
      param_1[1] = param_1[1] + -1;
      param_1[2] = param_1[2] + 1;
      pbVar2 = (byte *)*param_1;
      *param_1 = *param_1 + 1;
      *(int *)(param_1[7] + 8) = *(int *)(param_1[7] + 8) + (uint)*pbVar2 * 0x100;
      *(undefined4 *)param_1[7] = 0xb;
      iVar4 = iVar5;
switchD_006048eb_caseD_b:
      if (param_1[1] == 0) {
        return iVar4;
      }
      param_1[1] = param_1[1] + -1;
      param_1[2] = param_1[2] + 1;
      pbVar2 = (byte *)*param_1;
      *param_1 = *param_1 + 1;
      *(int *)(param_1[7] + 8) = *(int *)(param_1[7] + 8) + (uint)*pbVar2;
      puVar3 = (undefined4 *)param_1[7];
      if (puVar3[1] == puVar3[2]) {
        *(undefined4 *)param_1[7] = 0xc;
LAB_00604c6f:
        return 1;
      }
      *puVar3 = 0xd;
      param_1[6] = (int)s_incorrect_data_check_00783e44;
      *(undefined4 *)(param_1[7] + 4) = 5;
      iVar4 = iVar5;
      break;
    case 9:
      goto switchD_006048eb_caseD_9;
    case 10:
      goto switchD_006048eb_caseD_a;
    case 0xb:
      goto switchD_006048eb_caseD_b;
    case 0xc:
      goto LAB_00604c6f;
    case 0xd:
      return -3;
    default:
      return -2;
    }
  } while( true );
}

