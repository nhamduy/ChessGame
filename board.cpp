#include "Board.h"
#include "GameExceptions.h"

#include <algorithm>
#include <cmath>
#include <numeric>
#include <stdexcept>

namespace boardgame {

Board Board::clone() const {
    Board copy{};//TAO BAN CO BAN SAO
    copy.pieces_.reserve(pieces_.size());//CAP PHAT BO NHO CHO DANH SACH QUAN CO
    for (const auto& piece : pieces_) {
        if (piece != nullptr) {
            copy.pieces_.push_back(piece->clone());//NHAN BAN TUNG QUAN CO
        }
    }
    return copy;//TRA VE BAN CO BAN SAO
}

void Board::placePiece(std::unique_ptr<GamePiece> piece) {
    if (piece == nullptr) {
        throw std::invalid_argument("Cannot place a null GamePiece on the board.");//KIEM TRA CON TRO QUAN CO CO BI RONG KHONG
    }
    const Position& pos = piece->getPosition();
    if (getPieceAt(pos) != nullptr) {
        throw std::logic_error(
            "Square " + pos.toAlgebraic() + " is already occupied."//kIEM TRA QUAN CO DANG TRO VAO CO QUAN NAO KHAC CHUA
        );
    }
    if (piece->getType() == PieceType::King && findKing(piece->getColor()) != nullptr) {
        throw std::logic_error(
            "Cannot place more than one King of the same color on the board."//KIEM TRA QUAN CO KING CHUAN BI APPLY VAO DA CO CHUA 
        );
    }
    pieces_.push_back(std::move(piece));//CHINH THUC CHO QUAN CO VAO BAN CO.
}
//Chi doc duoc thong tin
const GamePiece* Board::getPieceAt(const Position& pos) const noexcept {
    const auto it = std::find_if(
        pieces_.begin(),
        pieces_.end(),
        [&pos](const std::unique_ptr<GamePiece>& p) {
            return p != nullptr && p->getPosition() == pos;//TIM RA VI TRI QUAN CO CUNG VI TRI VOI POS TRUYEN VAO
        }
    );
    return (it != pieces_.end()) ? it->get() : nullptr;//TRA VE it
}
//CO THE THAY DOI DUOC THONG TIN (SAME GETPIECEAT)
GamePiece* Board::findPieceMutable(const Position& pos) noexcept {
    const auto it = std::find_if(
        pieces_.begin(),
        pieces_.end(),
        [&pos](const std::unique_ptr<GamePiece>& p) {
            return p != nullptr && p->getPosition() == pos;
        }
    );
    return (it != pieces_.end()) ? it->get() : nullptr;
}

const GamePiece* Board::findKing(PieceColor color) const noexcept {
    const auto it = std::find_if(
        pieces_.begin(),
        pieces_.end(),
        [color](const std::unique_ptr<GamePiece>& p) {
            return p != nullptr &&
                   p->getColor() == color &&
                   p->getType() == PieceType::King;//TIM XEM CO VUA CO COLOR DUOC TRUYEN VAO HAY KHONG
        }
    );
    return (it != pieces_.end()) ? it->get() : nullptr;
}

bool Board::isSquareAttacked(const Position& target, PieceColor attackerColor) const noexcept {
    return std::any_of(
        pieces_.begin(),
        pieces_.end(),
        [this, &target, attackerColor](const std::unique_ptr<GamePiece>& p) {
            return p != nullptr &&
                   p->getColor() == attackerColor &&//CHON QUAN PHE DICH                 
                   p->isValidMove(target, *this);//HOI TRUC TIEP QUAN CO P XEM VOI BAN CO HIEN TAI CO DI TOI AN DUOC QUAN CO TAI TARGET KO
        }
    );
}

bool Board::isInCheck(PieceColor kingColor) const {
    const GamePiece* king = findKing(kingColor);//TIM VI TRI VUA TREN BAN CO.
    if (king == nullptr) {
        throw std::logic_error("Board invariant violated: King not found on the board.");//KIEM TRA TINH TOAN VEN CUA BAN CO.
    }
    const PieceColor opponentColor = (kingColor == PieceColor::White) ? PieceColor::Black : PieceColor::White;//XAC DINH MAU PHE CUA DOI THU.
    return isSquareAttacked(king->getPosition(), opponentColor);//KIEM O VUA CUA MINH DANG DUNG CO BI TAN CONG KHONG.
}

bool Board::isPathClear(const Position& from, const Position& to) const noexcept {
    const Offset diff = to - from;

    const int stepRow = (diff.dRow == 0) ? 0 : (diff.dRow > 0 ? 1 : -1);
    const int stepCol = (diff.dCol == 0) ? 0 : (diff.dCol > 0 ? 1 : -1);

    if (diff.dRow != 0 && diff.dCol != 0 && std::abs(diff.dRow) != std::abs(diff.dCol)) {
        return false;
    }// kiem tra co di thang hang hay di cheo khong

    int curRow = from.getRow() + stepRow;// khoi tao o tiep theo de kiem tra
    int curCol = from.getCol() + stepCol;
    // duyet den o truoc to
    while (curRow != to.getRow() || curCol != to.getCol()) {
        if (getPieceAt(Position{curRow, curCol}) != nullptr) {
            return false;// neu tren duong duyet gap vat can thi dung tra ve false
        }
        curRow += stepRow;
        curCol += stepCol;
    }
    return true;
}

void Board::movePiece(const Position& from, const Position& to) {
    GamePiece* movingPiece = findPieceMutable(from);
    if (movingPiece == nullptr) {
        throw InvalidMoveException(
            "No piece found at source square " + from.toAlgebraic() + "."//TIM QUAN CO O FROM
        );
    }
    //KIEM TRA DI TOI TO CO DUOC KHONG
    if (!movingPiece->isValidMove(to, *this)) {
        throw InvalidMoveException(
            "Illegal move for " + movingPiece->getName() + " from " +
            from.toAlgebraic() + " to " + to.toAlgebraic() + "."
        );
    }
    //NEU O DICH LA VUA THI NEM LOI
    const GamePiece* targetOccupant = getPieceAt(to);
    if (targetOccupant != nullptr && targetOccupant->getType() == PieceType::King) {
        throw InvalidMoveException(
            "Cannot capture a King directly at square " + to.toAlgebraic() + "."
        );
    }
    //AN QUAN
    std::erase_if(pieces_, [&to](const std::unique_ptr<GamePiece>& p) {
        return p != nullptr && p->getPosition() == to;
    });
    //CAP NHAT VI TRI MOI CHO QUAN CO
    movingPiece->updatePositionAfterMove(to);
}
//TINH DIEM CUA PHE COLOR DO MINH CHUYEN VAO
int Board::calculateMaterialScore(PieceColor color) const noexcept {
    return std::accumulate(
        pieces_.begin(),
        pieces_.end(),
        0,
        [color](int sum, const std::unique_ptr<GamePiece>& piece) {
            if (piece != nullptr && piece->getColor() == color &&
                piece->getType() != PieceType::King) {
                return sum + piece->getPointValue();
            }
            return sum;
        }
    );
}

void Board::display(std::ostream& os) const {
    os << "  a b c d e f g h\n";
    for (int r = Position::BOARD_SIZE - 1; r >= 0; --r) {
        os << (r + 1) << ' ';
        for (int c = 0; c < Position::BOARD_SIZE; ++c) {
            const GamePiece* piece = getPieceAt(Position{r, c});
            os << (piece != nullptr ? piece->getSymbol() : '.') << ' ';
        }
        os << (r + 1) << '\n';
    }
    os << "  a b c d e f g h\n";
}

} 