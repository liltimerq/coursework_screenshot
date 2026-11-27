#include <QtTest>
#include "../src/annotation.hpp"

class TestAnnotation : public QObject {
    Q_OBJECT

private slots:
    void testEmptyByDefault();
    void testAddAndUndo();
    void testClear();
    void testIgnoreNoneTool();
};

void TestAnnotation::testEmptyByDefault()
{
    AnnotationModel model;
    QVERIFY(model.isEmpty());
    QCOMPARE(model.count(), 0);
}

void TestAnnotation::testAddAndUndo()
{
    AnnotationModel model;

    Annotation first;
    first.type = ToolType::Rectangle;
    first.color = Qt::red;
    first.thickness = 2;

    Annotation second;
    second.type = ToolType::Arrow;
    second.color = Qt::blue;
    second.thickness = 4;

    model.addAnnotation(first);
    model.addAnnotation(second);
    QCOMPARE(model.count(), 2);
    QVERIFY(!model.isEmpty());

    model.undo();
    QCOMPARE(model.count(), 1);
    QCOMPARE(model.items().first().type, ToolType::Rectangle);

    model.undo();
    QVERIFY(model.isEmpty());
    QCOMPARE(model.count(), 0);

    // Повторный undo на пустой модели не должен падать
    model.undo();
    QVERIFY(model.isEmpty());
}

void TestAnnotation::testClear()
{
    AnnotationModel model;
    Annotation item;
    item.type = ToolType::Pencil;
    model.addAnnotation(item);
    model.addAnnotation(item);

    QCOMPARE(model.count(), 2);
    model.clear();
    QVERIFY(model.isEmpty());
    QCOMPARE(model.count(), 0);
}

void TestAnnotation::testIgnoreNoneTool()
{
    AnnotationModel model;
    Annotation noneItem;
    noneItem.type = ToolType::None;

    model.addAnnotation(noneItem);
    QVERIFY(model.isEmpty());
    QCOMPARE(model.count(), 0);
}

QTEST_MAIN(TestAnnotation)
#include "test_annotation.moc"
